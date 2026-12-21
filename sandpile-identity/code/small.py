"""Sandpile identity on a small wired n by n square. Python 3, no dependencies."""


def stabilize(a):
    n = len(a)
    a = [row[:] for row in a]
    while True:
        changed = False
        for y in range(n):
            for x in range(n):
                if a[y][x] < 4:
                    continue
                q, a[y][x] = divmod(a[y][x], 4)
                changed = True
                for i, j in ((x-1, y), (x+1, y), (x, y-1), (x, y+1)):
                    if 0 <= i < n and 0 <= j < n:
                        a[j][i] += q
        if not changed:
            return a


def identity(n):
    s = stabilize([[6] * n for _ in range(n)])
    return stabilize([[6 - h for h in row] for row in s])


if __name__ == "__main__":
    for row in identity(3):
        print(*row)
