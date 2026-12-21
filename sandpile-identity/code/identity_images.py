"""Lossless sandpile atlas from odd_identity.c's triangular byte stream.

Dependencies: numpy, scipy, tifffile and Pillow. No image is used as input.
Example: python identity_images.py 59049 59049.bin output_directory
"""
import argparse
import base64
import gzip
import json
from pathlib import Path
import zlib

import numpy as np
from PIL import Image
from scipy.spatial import cKDTree
import tifffile as tf


COLORS = ('#1a2137', '#78658f', '#e4d7b6', '#357e8d')
RGB = np.array([list(bytes.fromhex(c[1:])) for c in COLORS], dtype=np.int32)
TILE = 512


def length(n):
    m = n // 2
    return (m+1)*(m+2)//2


def offset(a, b):
    # The largest radius supported here is 29524, so all indices fit int32.
    r = np.maximum(a, b)
    return r*(r+1)//2 + np.minimum(a, b)


def sample(triangle, side, x, y, w, h):
    a = np.abs(np.arange(x, x+w, dtype=np.int32) - side//2)
    b = np.abs(np.arange(y, y+h, dtype=np.int32) - side//2)
    return triangle[offset(a[None, :], b[:, None])]


def aggregate(src, side, first):
    """Count heights 0,1,2 in each 3 by 3 block. Height 3 follows by subtraction."""
    small = side // 3
    # At first, a single 16-bit value holds all three counts in base 16.
    if first:
        out = np.empty(length(small), dtype=np.uint16)
        weights = np.array([1, 16, 256, 0], np.uint16)
    else:
        out = np.empty((length(small), 3), dtype=np.uint16)
    js = np.abs(np.arange(-1, side//2+1, dtype=np.int32))
    for i in range(small//2+1):
        radius = 3*i
        j = js[:3*(i+1)]
        block = src[offset(abs(radius-1), j)]
        if first:
            rows = weights[block]
            for r in (radius, radius+1):
                rows += weights[src[offset(r, j)]]
        else:
            rows = block
            for r in (radius, radius+1):
                rows += src[offset(r, j)]
        start = i*(i+1)//2
        out[start:start+i+1] = rows[0::3] + rows[1::3] + rows[2::3]
    if first:
        out = np.stack((out % 16, out//16 % 16, out//256), axis=1).astype('u1')
    return out


def mix(counts, area):
    # Exact area average in the chosen display RGB palette, rounded once.
    data = counts.astype(np.int32)
    return ((data @ (RGB[:3]-RGB[3]) + area*RGB[3] + area//2)//area).astype('u1')


def make_levels(raw, side):
    # The 220 possible mixtures of nine sites fit in a byte. Set aside
    # indices 0 to 3 for pure heights in the same order as the input.
    mixtures = [(a,b,c) for a in range(10) for b in range(10-a) for c in range(10-a-b)]
    pure = [(9,0,0), (0,9,0), (0,0,9), (0,0,0)]
    mixtures = np.array(pure + [t for t in mixtures if t not in pure], dtype='u1')
    palette = np.zeros((256, 3), 'u1')
    palette[:220] = mix(mixtures, 9)
    assert np.array_equal(palette[:4], RGB)
    lookup = np.zeros((10,10,10), 'u1')
    lookup[tuple(mixtures.T)] = np.arange(220)
    levels = {1:raw}
    counts = {}
    prev = raw
    for factor in (3,9,27,81,243):
        if side % factor or side//factor < 81:
            break
        prev = aggregate(prev, side//(factor//3), factor == 3)
        if factor == 3:
            levels[3] = lookup[tuple(prev.T)]
        else:
            counts[factor] = prev.astype('u1') if factor == 9 else prev
        print(f'Counted blocks at 1/{factor}', flush=True)
    # Reserve additional palette entries for the most common intermediate
    # tones. Only sub-resolution TIFF levels use nearest-colour mapping.
    tree = cKDTree(palette[:220])
    if counts:
        common = mix(counts[9][::23], 81)
        keys, freq = np.unique(common, axis=0, return_counts=True)
        dist = tree.query(keys)[0]
        for k in range(220,256):
            c = keys[np.argmax(freq * dist**2)]
            palette[k] = c
            dist = np.minimum(dist, np.linalg.norm(keys.astype(int)-c,axis=1))
        tree = cKDTree(palette)
    for factor, arr in counts.items():
        tones = mix(arr, factor**2)
        keys, inv = np.unique(tones.view('V3').ravel(),return_inverse=True)
        levels[factor] = tree.query(keys.view('u1').reshape(-1,3))[1].astype('u1')[inv]
    return levels, counts, palette, mixtures


def tiles(triangle, n):
    for y in range(0,n,TILE):
        for x in range(0,n,TILE):
            h, w = min(TILE,n-y), min(TILE,n-x)
            a = sample(triangle,n,x,y,w,h)
            if w != TILE or h != TILE:
                b = np.zeros((TILE,TILE), 'u1')
                b[:h,:w] = a
                a = b
            yield a


def write_tiff(path, side, levels, palette):
    with tf.TiffWriter(path, bigtiff=False) as t:
        for f, data in levels.items():
            n = side//f
            desc = (f'Wired square sandpile identity. {side} x {side}. '
                    'Full-resolution indices are heights 0 to 3. '
                    'Reduced levels show colour averages for viewing.')
            t.write(tiles(data,n), shape=(n,n), dtype='u1',
                    photometric='palette', colormap=(palette.T.astype('u2')*257),
                    compression=8, compressionargs={'level':5}, maxworkers=3,
                    tile=(TILE,TILE), metadata=None, description=desc,
                    subifds=len(levels)-1 if f == 1 else None,
                    subfiletype=0 if f == 1 else 1)
            print('Wrote TIFF',n,flush=True)


def verify_tiff(path, side, levels, palette):
    # Read the TIFF back and compare the entire decoded raster, including
    # every site of the base layer. Use a separate orbit calculation.
    with tf.TiffFile(path) as t:
        pages = [t.pages[0]] + list(t.pages[0].pages or [])
        assert len(pages)==len(levels)
        for page,(factor,triangle) in zip(pages,levels.items()):
            n = side//factor
            assert page.shape==(n,n) and page.is_tiled and page.compression==8
            assert np.array_equal(page.colormap.T//257,palette)
            total = 0
            hist = np.zeros(256,dtype=np.int64)
            for arr, pos, _ in page.segments(maxworkers=2):
                y, x = pos[2:4]
                h, w = min(TILE,n-y), min(TILE,n-x)
                xx = np.abs(np.arange(x,x+w,dtype='i4')-n//2)
                yy = np.abs(np.arange(y,y+h,dtype='i4')-n//2)
                a, b = xx[None,:], yy[:,None]
                index = np.where(a >= b, (a*a+a)//2+b, (b*b+b)//2+a)
                got = arr[0,:h,:w,0]
                if not np.array_equal(got,triangle[index]):
                    raise ValueError(f'TIFF error at {x},{y} level {factor}')
                total += h*w
                if factor==1:
                    hist += np.bincount(got.ravel(),minlength=256)
            assert total==n*n
            if factor==1:
                assert not hist[4:].any()
                print('Full-resolution TIFF counts',hist[:4].tolist(),flush=True)
            print(f'Checked all {total} pixels at 1/{factor}',flush=True)


def packed(data):
    pad = (-len(data))%4
    if pad:
        data = np.pad(data,(0,pad))
    b = data[0::4].copy()
    for s in (1,2,3):
        b |= data[s::4] << (2*s)
    for s in (0,1,2,3):
        assert np.array_equal((b >> (2*s)) & 3,data[s::4])
    return b


def write_viewer(path, side, levels, counts, mixtures):
    template = Path(__file__).with_name('identity_viewer.html.in').read_text()
    template = template.replace('%%SIDE%%', str(side)).replace('%%LABEL%%', f'{side:,}')
    template = template.replace('%%MIX%%',json.dumps(mixtures.ravel().tolist(),separators=(',',':')))
    template = template.replace('%%PALETTE%%',json.dumps(COLORS))
    template = template.replace('%%LEVELS%%',json.dumps(sorted(levels,reverse=True)))
    start,end = template.split('<!--PYRAMID-->')
    with path.open('w') as f:
        f.write(start)
        for scale in sorted(levels,reverse=True):
            if scale==1:
                v = packed(levels[1])
            elif scale==3:
                v = levels[3]
            else:
                v = counts[scale].astype('u1' if scale==9 else '<u2',copy=False)
            block = zlib.compress(v.tobytes(),6)
            f.write(f'<script type="application/octet-stream" id="z{scale}">')
            f.write(base64.b64encode(block).decode('ascii'))
            f.write('</script>\n')
        f.write(end)


def build(n, filename, dest, mode):
    assert n%2==1 and n%243==0 and 729<=n<=59049
    raw = np.memmap(filename, mode='r',dtype='u1')
    if len(raw)!=length(n) or raw.max()>3 or raw[0]!=0:
        raise ValueError('Invalid data for this side')
    dest.mkdir(exist_ok=True,parents=True)
    levels,counts,palette,mixes = make_levels(raw,n)
    stem = dest / f'identity_{n}'
    if mode in ('all','viewer'):
        write_viewer(stem.with_suffix('.html'), n, levels, counts, mixes)
    factor = min(counts,key=lambda k:abs(n//k-2187)) if counts else 3
    if factor==3:
        preview=palette[sample(levels[3],n//3,0,0,n//3,n//3)]
    else:
        preview=sample(mix(counts[factor],factor**2), n//factor, 0, 0, n//factor, n//factor)
    Image.fromarray(preview).save(stem.with_name(stem.name+'_overview.png'))
    if mode=='viewer':
        return
    write_tiff(stem.with_suffix('.tif'),n,levels,palette)
    verify_tiff(stem.with_suffix('.tif'),n,levels,palette)
    with gzip.open(str(stem)+'.bin.gz','wb',compresslevel=6) as f:
        f.write(raw)
    with gzip.open(str(stem)+'.bin.gz','rb') as f:
        for start in range(0,len(raw),1<<22):
            if f.read(1<<22)!=raw[start:start+(1<<22)].tobytes():
                raise ValueError('Compressed archive mismatch')
        assert not f.read(1)
    print('Verified triangular archive',flush=True)


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('n',type=int)
    p.add_argument('binary',type=Path)
    p.add_argument('out',type=Path)
    p.add_argument('--mode',choices=('viewer','tiff','all'),default='all')
    args=p.parse_args()
    build(args.n,args.binary,args.out,args.mode)
