"""Decode the viewer's scale-1.bin into input for check_odd_identity.c.

Usage: python3 unpack.py scale-1.bin identity-59049.bin
Standard library only. The output file must be new.
"""
import argparse
from pathlib import Path
import zlib

SIDE = 59049
M = SIDE // 2
COUNT = (M + 1) * (M + 2) // 2


def unpack(src, dest):
    # The viewer stores four representatives per byte, low pair first.
    tables = [bytes((i >> shift) & 3 for i in range(256))
              for shift in (0, 2, 4, 6)]
    decoder = zlib.decompressobj()
    written = 0
    with src.open('rb') as binary, dest.open('xb') as out:
        while True:
            block = binary.read(65536)
            if not block:
                break
            packed = decoder.decompress(block)
            values = bytearray(4 * len(packed))
            for index, table in enumerate(tables):
                values[index::4] = packed.translate(table)
            if written + len(values) > COUNT:
                # This square has 4k+3 representatives and one zero pad.
                if written + len(values) != COUNT + 1 or values[-1] != 0:
                    raise ValueError('Unexpected height data or padding')
                values.pop()
            written += out.write(values)
        if not decoder.eof or decoder.unused_data or written != COUNT:
            raise ValueError('Incomplete or unexpected height data')
    print(f'Wrote {written:,} representatives to {dest}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('destination', type=Path)
    args = parser.parse_args()
    unpack(args.source, args.destination)
