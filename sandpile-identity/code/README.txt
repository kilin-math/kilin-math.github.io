Sandpile identity on a wired square
===================================

https://kilin-math.github.io/sandpile-identity/

Three ways to use these files
-----------------------------

1. A small example in Python 3, with no external packages

    python3 small.py

This prints the identity on the 3 by 3 square. The function identity(n)
uses two stabilizations on the full grid and is intended for small n.

2. Compute an odd square with a C11 compiler

    cc -std=c11 -O3 odd_identity.c -o solve
    cc -std=c11 -O3 check_odd_identity.c -o check
    ./solve 729 small.bin
    ./check 729 small.bin

At 729, expect 1,232,892 grains, q(center) = 88873 and 66,795 orbits.
To reproduce the large run, use 59049 in place of 729 and a new filename.
Allow about 2–3 GB of RAM for the large solver. It accepts odd sides 3
through 59049. It stops on an arithmetic, height or retry failure.

Optional faster macOS build using odd_identity_bands.h and Dispatch

    cc -std=c11 -O3 -DFAST_BANDS odd_identity.c -o fast
    ./fast 59049 large.bin
    ./check 59049 large.bin

3. Check all 3,486,784,401 sites without rerunning the large solver

    cc -std=c11 -O3 check_odd_identity.c -o check
    curl -fLO https://kilin-math.github.io/sandpile-identity/viewer/scale-1.bin
    python3 unpack.py scale-1.bin published.bin
    ./check 59049 published.bin

Use an empty working directory for data downloads or save the linked
scale-1.bin from the website. The decoded file is 435,877,575 bytes.
Compare the checker output with verification.txt. It recovers an integer
potential and runs the burning test directly on the heights. Failure of its
particular reconstruction does not in general disprove the identity.

Reading the uncompressed binary
-------------------------------

For odd side n = 2m+1, the origin is at the center. For |x|, |y| <= m set
i = max(|x|, |y|) and j = min(|x|, |y|). The height is the byte at offset
i*(i+1)//2+j, starting at offset 0. For example, in Python 3

    def height(file, n, x, y):
        j, i = sorted((abs(x), abs(y)))
        if i > n//2:
            raise IndexError((x, y))
        file.seek(i*(i+1)//2 + j)
        return file.read(1)[0]

    with open("published.bin", "rb") as f:
        print([height(f, 59049, x, 0) for x in (0, 1, 12307, 12308)])

Expected output is [0, 1, 1, 2]. The compressed scale-1.bin used online
is a zlib stream with four 2-bit heights per byte, low pair first.

Making a lossless image and offline viewer
------------------------------------------

The optional exporter requires Python 3 with numpy, scipy, Pillow and
tifffile. Keep identity_viewer.html.in next to identity_images.py.
Run in a fresh directory, or choose a new output directory.

    python3 -m pip install numpy scipy Pillow tifffile
    python3 identity_images.py 729 small.bin pictures

Or with the published data

    python3 identity_images.py 59049 published.bin large-pictures

The exporter supports odd multiples of 243 from 729 through 59049.
It writes a tiled TIFF, a PNG overview, an offline HTML viewer and a
gzip archive. Only the base TIFF indices and the finest viewer layer
give individual heights. Reduced layers represent local averages.
Use --mode viewer to omit the TIFF and archive.
