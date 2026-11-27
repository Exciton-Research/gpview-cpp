#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Check release checksums, relocation, rendering, and startup errors locally."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import platform
import shutil
import struct
import subprocess
import tempfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('package_dir', type=Path)
    parser.add_argument('--output-dir', type=Path, required=True)
    args = parser.parse_args()
    packages = args.package_dir.resolve()
    results = args.output_dir.resolve()
    results.mkdir(parents=True, exist_ok=True)
    if not shutil.which('xvfb-run'):
        parser.error('Install xvfb and xauth for isolated graphical checks.')
    env = os.environ.copy()
    for name in ('DISPLAY', 'LD_LIBRARY_PATH', 'LD_PRELOAD', 'PYTHONPATH'):
        env.pop(name, None)
    env['LIBGL_ALWAYS_SOFTWARE'] = '1'
    checks = []

    def check(name, command, expected=0, graphical=False, cwd=None):
        if graphical:
            command = ['xvfb-run', '-a', *map(str, command)]
        process = subprocess.run(list(map(str, command)), env=env, cwd=cwd,
                                 text=True, stdout=subprocess.PIPE,
                                 stderr=subprocess.STDOUT, timeout=90)
        (results / (name + '.log')).write_text(process.stdout)
        if process.returncode != expected:
            raise RuntimeError(f'{name}: expected exit {expected}, got {process.returncode}; see {results}')
        checks.append(name)

    def png(name):
        data = (results / name).read_bytes()
        if data[:8] != b'\x89PNG\r\n\x1a\n' or min(struct.unpack('>II', data[16:24])) < 100:
            raise RuntimeError(f'Missing or invalid rendered image: {name}')

    verified_files = set()
    for line in (packages / 'SHA256SUMS').read_text().splitlines():
        digest, filename = line.split(maxsplit=1)
        filename = filename.lstrip('*')
        if Path(filename).name != filename:
            raise RuntimeError('Checksum manifest contains a nonlocal filename.')
        actual = hashlib.sha256((packages / filename).read_bytes()).hexdigest()
        if digest != actual:
            raise RuntimeError(f'Checksum mismatch: {filename}')
        verified_files.add(filename)
    checks.append('checksums')
    archives = list(packages.glob('GPView-*-linux-x86_64.tar.gz'))
    if len(archives) != 1:
        parser.error('Expected exactly one Linux release archive.')
    name = archives[0].name.removesuffix('.tar.gz')
    appimage = packages / (name + '.AppImage')
    if not {archives[0].name, appimage.name}.issubset(verified_files):
        raise RuntimeError('The archive and AppImage must both be listed in SHA256SUMS.')
    with tempfile.TemporaryDirectory(prefix='gpview relocation ') as temporary:
        stage = Path(temporary)
        subprocess.run(['tar', '-xzf', str(archives[0]), '-C', str(stage)], check=True)
        application = stage / name
        executable = application / 'GPView'
        check('archive-version', [executable, '--version'])
        check('archive-help', [executable, '--help'])
        check('unknown-option', [executable, '--unknown-option'], expected=2)
        check('missing-display', [executable], expected=1)
        check('missing-input', [executable, '--open', application / 'missing.xyz'], expected=1, graphical=True)
        check('unsupported-input', [executable, '--open', application / 'README.txt'], expected=1, graphical=True)
        for kind, filename in [('water', 'water.xyz'), ('cube', 'synthetic-orbital.cube')]:
            image = f'archive-{kind}.png'
            check('archive-' + kind, [executable, '--open', application / 'examples' / filename,
                                     '--screenshot', results / image], graphical=True)
            png(image)
        check('unwritable-screenshot', [executable, '--smoke-test', '--screenshot',
                                       stage / 'missing-directory/image.png'], expected=1, graphical=True)
        check('appimage-version', [appimage, '--appimage-extract-and-run', '--version'], cwd=stage)
        check('appimage-water', [appimage, '--appimage-extract-and-run', '--smoke-test',
                                 results / 'appimage-water.png'], graphical=True, cwd=stage)
        png('appimage-water.png')
        metadata = json.loads((application / 'BUILD-INFO.json').read_text())
    report = {'status': 'passed', 'checks': checks, 'commit': metadata['commit'],
              'dirty_source': metadata['dirty_source'], 'kernel': platform.release(),
              'runtime_os': Path('/etc/os-release').read_text()}
    (results / 'verification.json').write_text(json.dumps(report, indent=2) + '\n')
    print(f'Passed {len(checks)} package checks. Results: {results}')


if __name__ == '__main__':
    main()
