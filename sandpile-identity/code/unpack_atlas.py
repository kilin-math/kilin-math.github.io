"""Fetch only the exact tiles, or read a downloaded viewer directory. Python 3."""
import argparse
from pathlib import Path
import time
from urllib.request import urlopen
import zlib


def read(root, rel):
    if not root.startswith('https://'):
        return (Path(root)/rel).read_bytes()
    for attempt in range(4):
        try:
            with urlopen(root.rstrip('/')+'/'+rel, timeout=60) as f:
                return f.read()
        except OSError:
            if attempt==3:
                raise
            time.sleep(2**attempt)


def unpack(n, root, filename):
    m = n//2
    t = 2048
    shifts = [bytes((i >> b) & 3 for i in range(256)) for b in (0,2,4,6)]
    with filename.open('xb') as out:
        for I in range(0,m+1,t):
            tiles = []
            for J in range(0,I+1,t):
                data = zlib.decompress(read(root, f'1/{I//t}-{J//t}.bin'))
                if len(data)!=t*t//4:
                    raise ValueError('bad tile')
                tiles.append(data)
            buf = bytearray(I+t)
            view = memoryview(buf)
            for i in range(I,min(I+t,m+1)):
                k = (i-I)*(t//4)
                packed = b''.join(tile[k:k+t//4] for tile in tiles)
                for j, table in enumerate(shifts):
                    buf[j::4] = packed.translate(table)
                out.write(view[:i+1])
            print(f'Unpacked through row {min(I+t-1,m)} of {m}', flush=True)
        if out.tell()!=(m+1)*(m+2)//2:
            raise ValueError('incorrect length')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('side', type=int, choices=[19683,59049,177147])
    p.add_argument('directory_or_https_url')
    p.add_argument('output', type=Path)
    a = p.parse_args()
    unpack(a.side, a.directory_or_https_url, a.output)
