"""Reproduce the refined sandpile identity from scratch using a C11 compiler.

Place this file and all C sources and headers from the ZIP in the same folder.
The output directory must be new unless --resume is supplied after a checkpoint.
"""
import argparse
import os
from pathlib import Path
import platform
import shlex
import subprocess
import time

SRC = Path(__file__).resolve().parent


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('side', type=int, choices=[729,2187,6561,19683,59049,177147])
    parser.add_argument('directory', type=Path)
    parser.add_argument('--resume', action='store_true')
    parser.add_argument('--openmp', action='store_true', help='use OpenMP for the last level')
    parser.add_argument('--serial', action='store_true', help='disable macOS Dispatch')
    parser.add_argument('--jobs', type=int, default=5, help='workers at the last level')
    parser.add_argument('--atlas', action='store_true', help='make viewer after verification for sides of at least 19683')
    args = parser.parse_args()
    if not 1 <= args.jobs <= 128 or (args.serial and args.openmp):
        parser.error('choose 1 to 128 workers and at most one parallelism option')
    n = args.side
    if args.atlas and n < 19683:
        parser.error('the atlas requires side 19683 or higher')
    work = args.directory.resolve()
    mac = platform.system() == 'Darwin' and not args.serial
    cc = shlex.split(os.environ.get('CC','cc')) + ['-O3', '-std=c11']
    dispatch = ['-DFAST_BANDS'] if mac else []
    final = ['-fopenmp'] if args.openmp else dispatch
    if not args.resume:
        work.mkdir(parents=True, exist_ok=False)
        for name, file, flags in [
            ('coarse','odd_identity.c',[*dispatch,'-DODD_EXPERIMENTS']),
            ('wide','wide_identity.c',[*final,f'-DJOBS={args.jobs}']),
            ('check','check_wide.c',[])]:
            source = SRC / file
            if not source.is_file() and file == 'odd_identity.c':
                source = SRC.parent / file
            subprocess.run([*cc,*flags,source,'-o',work/name],check=True)
    elif not (work/'state').is_file():
        parser.error('no checkpoint in this directory')

    def run(*cmd):
        print('Running',*cmd,flush=True)
        started = time.monotonic()
        subprocess.run(cmd, cwd=work, check=True)
        print(f'Elapsed {time.monotonic()-started:.3f} s',flush=True)

    if not args.resume:
        # Either small grid can also be regenerated from a certified height file
        # with ./check N N.bin N.q. The output is native-endian uint32.
        for k in (n//9,n//3):
            run('./coarse',str(k),f'{k}.bin','refined')
            run('./check',str(k),f'{k}.bin',f'{k}.q')
    run('./wide',str(n),f'{n}.bin',f'{n//3}.q',f'{n//9}.q','state',f'writing-{time.time_ns()}',
        *(['resume'] if args.resume else []))
    run('./check',str(n),f'{n}.bin')
    if args.atlas:
        import sys
        run(sys.executable,SRC/'make_atlas.py',str(n),f'{n}.bin','viewer')


if __name__ == '__main__':
    main()
