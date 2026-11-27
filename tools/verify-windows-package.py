#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Verify a relocated Windows package on Windows or, explicitly, under Wine."""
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
import zipfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('package', type=Path, help='Extracted package directory or release ZIP')
    parser.add_argument('--output-dir', type=Path, required=True)
    parser.add_argument('--runner', type=Path, help='Wine executable; results are labeled as non-native')
    args = parser.parse_args()
    if platform.system() != 'Windows' and not args.runner:
        parser.error('Native Windows is required unless --runner explicitly selects Wine.')
    package = args.package.resolve()
    results = args.output_dir.resolve()
    results.mkdir(parents=True, exist_ok=True)
    env = os.environ.copy()
    for key in ('WINEPATH', 'LD_LIBRARY_PATH', 'LD_PRELOAD', 'PYTHONPATH'):
        env.pop(key, None)
    if args.runner:
        env['WINEPATH'] = ''
        env['WINEDEBUG'] = '-all'
        env['LIBGL_ALWAYS_SOFTWARE'] = '1'
        env['PATH'] = '/usr/bin:/bin'
    else:
        env['PATH'] = str(Path(env.get('SystemRoot', r'C:\Windows')) / 'System32')
    checks = []
    with tempfile.TemporaryDirectory(prefix='GPView relocation ') as temporary:
        temporary = Path(temporary)
        if package.is_dir():
            application = temporary / 'GPView package'
            shutil.copytree(package, application)
        else:
            verified = {}
            for line in (package.parent / 'SHA256SUMS').read_text().splitlines():
                digest, name = line.split(maxsplit=1)
                if Path(name).name != name:
                    raise RuntimeError('Invalid checksum filename')
                verified[name] = digest
            if hashlib.sha256(package.read_bytes()).hexdigest() != verified.get(package.name):
                raise RuntimeError('ZIP checksum mismatch')
            with zipfile.ZipFile(package) as stream:
                stream.extractall(temporary)
            directories = [path for path in temporary.iterdir() if path.is_dir()]
            if len(directories) != 1:
                raise RuntimeError('The ZIP must contain one application directory')
            application = directories[0]
            checks.append('zip-checksum')
        executable = application / 'bin/gpview.exe'
        metadata = json.loads((application / 'BUILD-INFO.json').read_text())
        if hashlib.sha256(executable.read_bytes()).hexdigest() != metadata['executable_sha256']:
            raise RuntimeError('Executable checksum mismatch')
        for library in metadata['libraries']:
            path = application / 'bin' / library['file']
            if hashlib.sha256(path.read_bytes()).hexdigest() != library['sha256']:
                raise RuntimeError(f'Bundled DLL checksum mismatch: {path.name}')
        checks.append('dll-checksums')

        def argument(value):
            value = str(value)
            if args.runner and value.startswith('/'):
                return 'Z:' + value.replace('/', '\\')
            return value

        def check(name, arguments, expected=0):
            command = [argument(executable), *map(argument, arguments)]
            if args.runner:
                command.insert(0, str(args.runner.resolve()))
            process = subprocess.run(command, env=env, cwd=temporary, text=True,
                                     stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                     errors='replace', timeout=90)
            (results / (name + '.log')).write_text(process.stdout)
            if process.returncode != expected:
                raise RuntimeError(f'{name}: expected exit {expected}, got {process.returncode}; see {results}')
            checks.append(name)

        def png(name):
            data = (results / name).read_bytes()
            if data[:8] != b'\x89PNG\r\n\x1a\n' or min(struct.unpack('>II', data[16:24])) < 100:
                raise RuntimeError(f'Invalid screenshot: {name}')

        check('desktop-version', ['--version'])
        check('desktop-help', ['--help'])
        check('unknown-option', ['--unknown-option'], 2)
        check('missing-option-value', ['--open'], 2)
        check('missing-input', ['--open', application / 'missing.xyz'], 1)
        check('unsupported-input', ['--open', application / 'README.txt'], 1)
        (temporary / 'empty.xyz').touch()
        check('empty-input', ['--open', temporary / 'empty.xyz'], 1)
        for kind, filename in [('water', 'water.xyz'), ('cube', 'synthetic-orbital.cube')]:
            image = kind + '.png'
            check('render-' + kind, ['--open', application / 'examples' / filename,
                                     '--screenshot', results / image])
            png(image)
        check('unwritable-screenshot', ['--smoke-test', '--screenshot',
                                        temporary / 'missing-directory/image.png'], 1)
        check('render-smoke', ['--smoke-test', results / 'smoke.png'])
        png('smoke.png')
    report = {'status': 'passed', 'checks': checks, 'commit': metadata['commit'],
              'dirty_source': metadata['dirty_source'],
              'validation_runtime': 'Wine on Linux' if args.runner else 'Windows',
              'native_windows_verified': not bool(args.runner),
              'host': platform.platform()}
    (results / 'verification.json').write_text(json.dumps(report, indent=2) + '\n')
    print(f'Passed {len(checks)} Windows package checks ({report["validation_runtime"]}).')


if __name__ == '__main__':
    main()
