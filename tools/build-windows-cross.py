#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Build and package a Windows x64 preview on Linux using pinned dependencies."""
import argparse
import concurrent.futures
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import urllib.request

SOURCE = Path(__file__).resolve().parents[1]


def run(*arguments, **kwargs):
    subprocess.run(list(map(str, arguments)), check=True, **kwargs)


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--work-dir', type=Path, required=True)
    parser.add_argument('--output-dir', type=Path, default=SOURCE / 'dist/windows')
    parser.add_argument('--wine', type=Path, default=Path('/usr/lib/wine/wine64'))
    parser.add_argument('--jobs', type=int, default=2)
    parser.add_argument('--allow-dirty', action='store_true')
    args = parser.parse_args()
    for program in ('cmake', 'ctest', 'ninja', 'git', 'tar', 'zstd', 'xvfb-run',
                    'x86_64-w64-mingw32-g++', 'x86_64-w64-mingw32-objdump',
                    'x86_64-w64-mingw32-windres'):
        if not shutil.which(program):
            parser.error(f'Missing builder tool: {program}; see packaging/windows/Dockerfile')
    if not args.wine.is_file():
        parser.error('Set --wine to a Wine x86-64 executable.')
    work = args.work_dir.resolve()
    work.mkdir(parents=True, exist_ok=True)
    downloads = work / 'downloads'
    downloads.mkdir(exist_ok=True)
    lock = json.loads((SOURCE / 'packaging/windows/dependencies.lock.json').read_text())

    def download(item):
        path = downloads / item.get('filename', item.get('url', '').rsplit('/', 1)[-1])
        if not path.exists():
            url = item.get('url', lock['repository'] + path.name)
            partial = path.with_name(path.name + '.partial')
            urllib.request.urlretrieve(url, partial)
            partial.replace(path)
        if digest(path) != item['sha256']:
            raise RuntimeError(f'Dependency checksum mismatch: {path.name}')
        return path

    with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
        list(pool.map(download, lock['packages'] + lock['sources'] + lock.get('license_overrides', [])))
    sdk = work / 'sdk/mingw64'
    sdk.parent.mkdir(exist_ok=True)
    for package in lock['packages']:
        stamp = sdk.parent / ('.extracted-' + package['sha256'])
        if not stamp.exists():
            run('tar', '--zstd', '-xf', downloads / package['filename'], '-C', sdk.parent)
            stamp.touch()
    sources = {item['name']: item for item in lock['sources']}
    fltk = work / 'fltk-source'
    armadillo = work / 'armadillo-source/armadillo-10.8.2'
    for name, directory in [('fltk', fltk), ('armadillo', armadillo)]:
        if not directory.exists():
            directory.mkdir(parents=True)
            run('tar', '-xf', download(sources[name]), '-C', directory, '--strip-components=1')
    toolchain = work / 'toolchain.cmake'
    toolchain.write_text('''set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR AMD64)
set(CMAKE_C_COMPILER x86_64-w64-mingw32-gcc)
set(CMAKE_CXX_COMPILER x86_64-w64-mingw32-g++)
set(CMAKE_RC_COMPILER x86_64-w64-mingw32-windres)
set(CMAKE_FIND_ROOT_PATH "''' + sdk.as_posix() + '''" /usr/x86_64-w64-mingw32)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
''')

    def build(source, directory, *options):
        run('cmake', '-S', source, '-B', directory, '-G', 'Ninja',
            f'-DCMAKE_TOOLCHAIN_FILE={toolchain}', '-DCMAKE_BUILD_TYPE=Release',
            f'-DCMAKE_PREFIX_PATH={sdk}', *options)
        run('cmake', '--build', directory, '--parallel', args.jobs)

    build(fltk, work / 'fltk-build', f'-DCMAKE_INSTALL_PREFIX={sdk}',
          '-DFLTK_BUILD_SHARED_LIBS=ON', '-DFLTK_BUILD_TEST=OFF', '-DFLTK_BUILD_FLUID=OFF',
          '-DFLTK_BUILD_EXAMPLES=OFF', '-DFLTK_BUILD_FLTK_OPTIONS=OFF')
    run('cmake', '--install', work / 'fltk-build')
    armadillo_prefix = work / 'armadillo-prefix'
    build(armadillo, work / 'armadillo-build', f'-DCMAKE_INSTALL_PREFIX={armadillo_prefix}',
          '-DOPENBLAS_PROVIDES_LAPACK=ON', '-DDETECT_HDF5=OFF', '-DBUILD_SMOKE_TEST=OFF')
    run('cmake', '--install', work / 'armadillo-build')
    runner = work / 'wine-runner.py'
    runner.write_text('#!' + sys.executable + '''
import subprocess, sys
arguments = ['Z:' + value.replace('/', '\\\\') if value.startswith('/') else value for value in sys.argv[1:]]
sys.exit(subprocess.run([''' + repr(str(args.wine.resolve())) + ''', *arguments]).returncode)
''')
    runner.chmod(0o755)
    build(SOURCE, work / 'build', '-DBUILD_TESTING=ON', '-DGPVIEW_BUILD_DYNAMICS=OFF',
          f'-DARMADILLO_INCLUDE_DIR={armadillo_prefix / "include"}',
          f'-DARMADILLO_LIBRARY={armadillo_prefix / "lib/libarmadillo.dll.a"}',
          f'-DCMAKE_CROSSCOMPILING_EMULATOR={runner}')
    # Map bundled DLLs to the verified package archives and copy their notices.
    notices = work / 'dependency-notices'
    if notices.exists():
        shutil.rmtree(notices)
    notices.mkdir()
    with tempfile.TemporaryDirectory(prefix='runtime-scan-', dir=work) as scan:
        run('cmake', f'-DGPVIEW_EXECUTABLE={work / "build/src/gpview.exe"}',
            f'-DGPVIEW_DESTINATION={scan}',
            f'-DGPVIEW_DLL_DIRECTORIES={armadillo_prefix / "bin"};{sdk / "bin"}',
            '-DGPVIEW_OBJDUMP=' + shutil.which('x86_64-w64-mingw32-objdump'),
            '-P', SOURCE / 'packaging/windows/CollectRuntime.cmake')
        needed = {path.name.lower() for path in Path(scan).glob('*.dll')}
        needed.discard('libarmadillo.dll')
        inventory = []
        for package in lock['packages']:
            entries = subprocess.check_output(['tar', '--zstd', '-tf', str(downloads / package['filename'])], text=True).splitlines()
            owned = {Path(entry).name.lower() for entry in entries if entry.lower().endswith('.dll')}
            if not needed.intersection(owned):
                continue
            needed.difference_update(owned)
            license_files = [entry for entry in entries if '/share/licenses/' in entry and not entry.endswith('/')]
            if not license_files:
                override = next((item for item in lock.get('license_overrides', [])
                                 if item['package'] == package['package']), None)
                if override is None:
                    raise RuntimeError(f'Missing dependency license texts: {package["package"]}')
                target = notices / package['package'] / 'LICENSE'
                target.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(download(override), target)
            for entry in license_files:
                relative = entry.split('/share/licenses/', 1)[1]
                target = notices / relative
                target.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(sdk.parent / entry, target)
            inventory.append(package)
        if needed:
            raise RuntimeError(f'Unknown runtime dependency owners: {sorted(needed)}')
    for name, text in [('fltk', fltk / 'COPYING'), ('armadillo', armadillo / 'LICENSE.txt')]:
        (notices / name).mkdir(exist_ok=True)
        shutil.copyfile(text, notices / name / text.name)
    (notices / 'DEPENDENCIES.json').write_text(json.dumps(
        {'runtime_packages': inventory, 'built_from_source': lock['sources'],
         'upstream_license_texts': lock.get('license_overrides', [])}, indent=2) + '\n')
    env = os.environ.copy()
    env.update(WINEPREFIX=str(work / 'wineprefix'), WINEARCH='win64', WINEDEBUG='-all',
               WINEPATH=';'.join('Z:' + str(path).replace('/', '\\') for path in
                                 [armadillo_prefix / 'bin', sdk / 'bin']))
    command = ['xvfb-run', '-a', sys.executable, SOURCE / 'tools/package-windows.py',
               '--build-dir', work / 'build', '--output-dir', args.output_dir.resolve(),
               '--runtime-dir', armadillo_prefix / 'bin', '--runtime-dir', sdk / 'bin',
               '--dependency-notices', notices, '--runner', args.wine.resolve(),
               '--objdump', shutil.which('x86_64-w64-mingw32-objdump')]
    if args.allow_dirty:
        command.append('--allow-dirty')
    run(*command, env=env)


if __name__ == '__main__':
    main()
