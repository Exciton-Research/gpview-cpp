#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Package an existing Windows build with its DLLs, notices, and runtime checks."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import platform
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import zipfile

SOURCE = Path(__file__).resolve().parents[1]


def run(*arguments, **kwargs):
    subprocess.run(list(map(str, arguments)), check=True, **kwargs)


def output(*arguments):
    return subprocess.check_output(list(map(str, arguments)), text=True).strip()


def checksum(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


def pe_architecture(path):
    with path.open('rb') as stream:
        if stream.read(2) != b'MZ':
            raise RuntimeError(f'Not a Windows executable: {path}')
        stream.seek(0x3c)
        offset = struct.unpack('<I', stream.read(4))[0]
        stream.seek(offset)
        if stream.read(4) != b'PE\x00\x00' or struct.unpack('<H', stream.read(2))[0] != 0x8664:
            raise RuntimeError(f'Expected an x86-64 Windows binary: {path}')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build-dir', type=Path, required=True)
    parser.add_argument('--output-dir', type=Path, default=SOURCE / 'dist/windows')
    parser.add_argument('--runtime-dir', action='append', type=Path, required=True,
                        help='Dependency DLL directory; repeat for separate SDKs')
    parser.add_argument('--dependency-notices', type=Path, required=True)
    parser.add_argument('--objdump', type=Path, help='PE-aware objdump, required for cross builds')
    parser.add_argument('--runner', type=Path, help='Wine executable for Linux-hosted preview checks')
    parser.add_argument('--allow-dirty', action='store_true')
    args = parser.parse_args()
    if platform.system() != 'Windows' and not (args.runner and args.objdump):
        parser.error('Use native Windows, or supply --runner and --objdump for a Wine-tested preview.')
    notices = args.dependency_notices.resolve()
    if not notices.is_dir() or not any(path.is_file() for path in notices.rglob('*')):
        parser.error('Provide copyright and license texts for every bundled dependency.')
    directories = [path.resolve() for path in args.runtime_dir]
    if any(not path.is_dir() for path in directories):
        parser.error('Every --runtime-dir must be an existing dependency directory.')
    git = ['git', '-c', f'safe.directory={SOURCE}', '-C', str(SOURCE)]
    dirty = bool(output(*git, 'status', '--porcelain'))
    if dirty and not args.allow_dirty:
        parser.error('Commit the source before release packaging; --allow-dirty is for local testing.')
    build = args.build_dir.resolve()
    cache = (build / 'CMakeCache.txt').read_text()
    configured_source = Path(re.search(r'^CMAKE_HOME_DIRECTORY:INTERNAL=(.+)$', cache, re.M)[1]).resolve()
    if configured_source != SOURCE:
        parser.error('The build directory must be configured from this source checkout.')
    version = re.search(r'^CMAKE_PROJECT_VERSION:STATIC=(.+)$', cache, re.M)[1]
    compiler_files = sorted(build.glob('CMakeFiles/*/CMakeCXXCompiler.cmake'))
    if not compiler_files:
        parser.error('The build directory is missing CMake compiler information.')
    compiler_information = compiler_files[-1].read_text()
    compiler = re.search(r'set\(CMAKE_CXX_COMPILER "([^"]+)"\)', compiler_information)[1]
    compiler_version = re.search(r'set\(CMAKE_CXX_COMPILER_VERSION "([^"]+)"\)', compiler_information)[1]
    run('cmake', '--build', build, '--config', 'Release', '--parallel', '2')
    # CTest uses the configured emulator for cross builds. A dependency PATH is
    # needed here; the relocated-package verifier below clears it afterwards.
    test_environment = os.environ.copy()
    if platform.system() == 'Windows':
        test_environment['PATH'] = os.pathsep.join(map(str, directories)) + os.pathsep + test_environment.get('PATH', '')
    run('ctest', '--test-dir', build, '-C', 'Release', '--output-on-failure', '--timeout', '90', env=test_environment)
    destination = args.output_dir.resolve()
    destination.mkdir(parents=True, exist_ok=True)
    preview = bool(args.runner)
    name = f'GPView-{version}-windows-x86_64' + ('-preview' if preview else '')
    with tempfile.TemporaryDirectory(prefix='gpview-windows-', dir=destination) as temporary:
        stage = Path(temporary) / name
        run('cmake', '--install', build, '--config', 'Release', '--prefix', stage)
        executable = stage / 'bin/gpview.exe'
        pe_architecture(executable)
        command = ['cmake', f'-DGPVIEW_EXECUTABLE={executable}',
                   f'-DGPVIEW_DESTINATION={stage / "bin"}',
                   '-DGPVIEW_DLL_DIRECTORIES=' + ';'.join(str(path).replace('\\', '/') for path in directories)]
        if args.objdump:
            command.append(f'-DGPVIEW_OBJDUMP={args.objdump.resolve()}')
        command += ['-P', SOURCE / 'packaging/windows/CollectRuntime.cmake']
        run(*command)
        libraries = []
        for library in sorted((stage / 'bin').glob('*.dll')):
            pe_architecture(library)
            libraries.append({'file': library.name, 'sha256': checksum(library)})
        (stage / 'bin/runtime-paths.txt').unlink()
        shutil.copytree(SOURCE / 'examples', stage / 'examples')
        shutil.copyfile(SOURCE / 'packaging/windows/README.txt', stage / 'README.txt')
        shutil.copytree(notices, stage / 'licenses/dependencies')
        shutil.copyfile(SOURCE / 'LICENSE', stage / 'licenses/LICENSE')
        shutil.copyfile(SOURCE / 'NOTICE', stage / 'licenses/NOTICE')
        metadata = {'project': 'GPView', 'version': version, 'license': 'Apache-2.0',
                    'commit': output(*git, 'rev-parse', 'HEAD'), 'dirty_source': dirty,
                    'architecture': 'x86_64', 'validation_runtime': 'Wine on Linux' if preview else 'Windows',
                    'native_windows_verified': not preview,
                    'compiler': compiler, 'compiler_version': compiler_version,
                    'executable_sha256': checksum(executable),
                    'libraries': libraries}
        if args.runner:
            metadata['wine_version'] = output(args.runner.resolve(), '--version')
        dependency_manifest = notices / 'DEPENDENCIES.json'
        if dependency_manifest.is_file():
            metadata['dependency_packages'] = json.loads(dependency_manifest.read_text())
        (stage / 'BUILD-INFO.json').write_text(json.dumps(metadata, indent=2) + '\n')
        # Test the actual package under a clean dependency search path.
        verify = [sys.executable,
                  SOURCE / 'tools/verify-windows-package.py', stage,
                  '--output-dir', destination / 'verification']
        if args.runner:
            verify += ['--runner', args.runner.resolve()]
        run(*verify)
        archive = destination / (name + '.zip')
        with zipfile.ZipFile(archive, 'w', compression=zipfile.ZIP_DEFLATED, compresslevel=9) as stream:
            for path in sorted(stage.rglob('*')):
                if path.is_file():
                    stream.write(path, str(Path(name) / path.relative_to(stage)))
        manifest = destination / (name + '.build-info.json')
        shutil.copyfile(stage / 'BUILD-INFO.json', manifest)
        (destination / 'SHA256SUMS').write_text(''.join(
            f'{checksum(path)}  {path.name}\n' for path in (archive, manifest)))
        print(archive)


if __name__ == '__main__':
    main()
