"""Compile the reconstruction as separate MSVC 4.2 function COMDATs."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / 'config/gog-1.02-d3d'


def compile_sources(runner, msvc, output):
    pins = json.loads((CONFIG / 'inputs.json').read_text())['msvc']
    for name, digest in pins.items():
        if hashlib.sha256((msvc / name).read_bytes()).hexdigest() != digest:
            raise ValueError(f'Unexpected toolchain input {name}')
    env = os.environ.copy()
    for key in ('CL', '_CL_', 'LINK', '_LINK_', 'LIBPATH'):
        env.pop(key, None)
    env['PATH'] = str(msvc / 'bin') + os.pathsep + env['PATH']
    env['INCLUDE'] = subprocess.check_output(
        [runner, 'path', '-w', msvc / 'include'], text=True).strip()
    output.mkdir(parents=True)
    sources = sorted(p for p in (ROOT / 'src').rglob('*') if p.suffix in ('.c', '.cpp'))
    if len({(p.stem, p.suffix) for p in sources}) != len(sources):
        raise ValueError('duplicate object path')

    options = json.loads((CONFIG / 'compile.json').read_text())

    def flags(path):
        special = options.get(path.name, [])
        language = '/TC' if '/TC' in special else '/TP'
        optimization = '/O1' if '/O1' in special else '/O2'
        return (language, optimization, *(f for f in special if f not in ('/TC', '/O1')))

    batches = []
    for ext in (".c", ".cpp"):
        dest = output / ext[1:]
        dest.mkdir()
        groups = {}
        for path in sources:
            if path.suffix == ext:
                groups.setdefault(flags(path), []).append(path)
        for switches, group in groups.items():
            for i in range(0, len(group), 20):
                files = [os.path.relpath(p, dest) for p in group[i:i+20]]
                batches.append([runner, '-C', dest, msvc / 'bin/CL.EXE',
                                '/nologo', '/c', '/MT', '/Gy', *switches, *files])

    def run(command):
        subprocess.run(command, env=env, check=True)

    with ThreadPoolExecutor(max_workers=8) as pool:
        list(pool.map(run, batches))
    for path in sources:
        obj = output / path.suffix[1:] / (path.stem + '.obj')
        if not obj.is_file() or not obj.stat().st_size:
            raise ValueError(f'Missing compiler output for {path.name}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('wibo', type=Path)
    parser.add_argument('msvc', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    compile_sources(args.wibo.resolve(), args.msvc.resolve(), args.output.resolve())
