"""Build the tiled web viewer for a verified odd square. Requires NumPy and Pillow."""
import argparse
import json
from pathlib import Path
import zlib

import numpy as np
from PIL import Image

COLORS = ('1a2137', '78658f', 'e4d7b6', '357e8d')
RGB = np.array([list(bytes.fromhex(c)) for c in COLORS], dtype=np.int32)
PURE = [(9, 0, 0), (0, 9, 0), (0, 0, 9), (0, 0, 0)]
MIX = np.array(PURE + [(a, b, c) for a in range(10) for b in range(10-a)
                       for c in range(10-a-b) if (a, b, c) not in PURE], dtype='u1')
LOOKUP = np.zeros((10, 10, 10), dtype='u1')
LOOKUP[tuple(MIX.T)] = np.arange(len(MIX))


def length(n):
    m = n // 2
    return (m+1)*(m+2)//2


def offset(a, b):
    # All products are computed in 64 bits, including the last corner.
    r = np.maximum(a, b).astype(np.int64)
    return r*(r+1)//2 + np.minimum(a, b)


def cross(src, n):
    if src[0] != 0:
        raise ValueError('center')
    for i in range(1, n//2+1):
        a = i*(i+1)//2
        if src[a] != 1 or np.any(src[a+1:a+i+1] != 2):
            return dict(radius=i-1, side=2*i-1, axis=int(src[a]), above=int(src[a+1]),
                        previous_axis=int(src[a-i]), previous_above=int(src[a-i+1]))
    raise ValueError('no edge')


def aggregate(src, side, factor):
    # Each row of the triangular result is a run of nonoverlapping 3x3 blocks.
    small = side // 3
    if factor == 3:
        out = np.empty(length(small), dtype='u1')
        weights = np.array([1, 16, 256, 0], np.uint16)
    else:
        out = np.empty((length(small), 3), dtype='u1' if factor == 9 else '<u2')
    js = np.abs(np.arange(-1, side//2+1, dtype=np.int64))
    for i in range(small//2+1):
        j = js[:3*(i+1)]
        rows = None
        for r in (abs(3*i-1), 3*i, 3*i+1):
            t = src[offset(r, j)]
            if factor == 3:
                t = weights[t]
            elif factor == 9:
                t = MIX[t]
            elif factor == 27:
                t = t.astype('<u2')
            if rows is None:
                rows = t
            else:
                rows += t
        v = rows[0::3] + rows[1::3] + rows[2::3]
        if factor == 3:
            v = LOOKUP[v % 16, v//16 % 16, v//256]
        start = i*(i+1)//2
        out[start:start+i+1] = v
    return out


def tiles(dest, f, side, src):
    # Row-major tiles in the folded (i,j) triangle. Unused cells are zero.
    t = 2048 if f == 1 else 1024
    m = side//2
    folder = dest / str(f)
    folder.mkdir()
    tile = np.empty((t,t) + src.shape[1:], dtype='u1')
    for I in range(0, m+1, t):
        stop = min(I+t, m+1)
        for J in range(0, I+1, t):
            tile.fill(0)
            for i in range(I, stop):
                k = min(t, i+1-J)
                a = i*(i+1)//2+J
                tile[i-I, :k] = src[a:a+k]
            v = tile.ravel()
            if f == 1:
                v = v[0::4] | (v[1::4]<<2) | (v[2::4]<<4) | (v[3::4]<<6)
            data = zlib.compress(v, 6)
            if zlib.decompress(data) != v.tobytes():
                raise ValueError('compression mismatch')
            (folder / f'{I//t}-{J//t}.bin').write_bytes(data)


def overview(src, n, f, name):
    area = f*f
    colors = ((src.astype('i4') @ (RGB[:3]-RGB[3]) + area*RGB[3] + area//2)//area).astype('u1')
    r = np.abs(np.arange(n, dtype='i8') - n//2)
    Image.fromarray(colors[offset(r[:,None],r)]).save(name, optimize=True)


def build(n, filename, dest):
    if n not in (19683,59049,177147) or filename.stat().st_size != length(n):
        raise ValueError('unexpected side or input size')
    dest.mkdir(parents=True, exist_ok=False)
    s = np.memmap(filename, mode='r', dtype='u1')
    info = cross(s, n)
    print(info, flush=True)
    (dest/'cross.json').write_text(json.dumps(info, indent=2)+'\n')
    for f in (1,3,9,27,81,243):
        if f > 1:
            s = aggregate(s, n//(f//3), f)
        if f <= 9:
            tiles(dest, f, n//f, s)
        else:
            (dest/f'scale-{f}.bin').write_bytes(zlib.compress(s, 6))
            if f in (81,243):
                overview(s, n//f, f, dest/('overview.png' if f==81 else 'preview.png'))
        print('Built resolution', f, flush=True)
    template = Path(__file__).with_name('atlas.html.in').read_text()
    html = (template.replace('@SIDE@', str(n)).replace('@LABEL@', f'{n:,}')
            .replace('@EDGE@', str(info['radius']+1))
            .replace('@MIXES@', ','.join(map(str,MIX.ravel()))))
    (dest/'index.html').write_text(html)


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('side', type=int)
    p.add_argument('input', type=Path)
    p.add_argument('output', type=Path)
    a = p.parse_args()
    build(a.side, a.input, a.output)
