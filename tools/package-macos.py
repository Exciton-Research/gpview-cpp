#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Build a native GPView app bundle, collect dependencies, and create a DMG."""
import argparse
import hashlib
import json
from pathlib import Path
import platform
import plistlib
import re
import shutil
import subprocess
import tempfile

SOURCE = Path(__file__).resolve().parents[1]
MACHO = {b'\xfe\xed\xfa\xce', b'\xce\xfa\xed\xfe', b'\xfe\xed\xfa\xcf', b'\xcf\xfa\xed\xfe',
         b'\xca\xfe\xba\xbe', b'\xbe\xba\xfe\xca', b'\xca\xfe\xba\xbf', b'\xbf\xba\xfe\xca'}


def run(*args, **kwargs):
    subprocess.run([str(arg) for arg in args], check=True, **kwargs)


def output(*args):
    return subprocess.check_output([str(arg) for arg in args], text=True).strip()


def sha256(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


def macho_files(directory):
    found = []
    for path in directory.rglob('*'):
        if path.is_file() and not path.is_symlink():
            with path.open('rb') as stream:
                if stream.read(4) in MACHO:
                    found.append(path)
    return found


def validate_dependencies(app, architecture):
    versions = []
    binaries = macho_files(app)
    for binary in binaries:
        run('lipo', binary, '-verify_arch', architecture)
        for line in output('otool', '-arch', architecture, '-L', binary).splitlines()[1:]:
            dependency = line.strip().split(' (', 1)[0]
            if dependency.startswith('/') and not dependency.startswith(('/usr/lib/', '/System/Library/')):
                raise RuntimeError(f'Unbundled library in {binary.name}: {dependency}')
        load_commands = output('otool', '-arch', architecture, '-l', binary)
        versions.extend(re.findall(r'\bminos (\d+(?:\.\d+)+)', load_commands))
        versions.extend(re.findall(r'LC_VERSION_MIN_MACOSX\s+cmdsize \d+\s+version (\d+(?:\.\d+)+)', load_commands))
    if not binaries:
        raise RuntimeError('The app bundle contains no native executable.')
    minimum = max(versions, key=lambda value: tuple(map(int, value.split('.')))) if versions else platform.mac_ver()[0]
    plist = app / 'Contents/Info.plist'
    with plist.open('rb') as stream:
        information = plistlib.load(stream)
    information['LSMinimumSystemVersion'] = minimum
    with plist.open('wb') as stream:
        plistlib.dump(information, stream)
    return binaries, minimum


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build-dir', type=Path, default=SOURCE / 'build-release-macos')
    parser.add_argument('--output-dir', type=Path, default=SOURCE / 'dist')
    parser.add_argument('--arch', choices=('arm64', 'x86_64'), default=platform.machine())
    parser.add_argument('--identity', help='Developer ID Application signing identity in the login keychain')
    parser.add_argument('--notary-profile', help='Existing notarytool keychain profile; no credentials are stored here')
    parser.add_argument('--unsigned', action='store_true', help='Create an explicitly labeled local development DMG')
    parser.add_argument('--dependency-notices', type=Path, help='Directory of runtime dependency copyright and license texts')
    parser.add_argument('--allow-dirty', action='store_true')
    parser.add_argument('--jobs', type=int, default=2)
    args = parser.parse_args()
    if platform.system() != 'Darwin':
        parser.error('A native macOS build host is required. This script cannot produce a verified Mac binary on Linux.')
    if not args.unsigned and (not args.identity or not args.notary_profile or not args.dependency_notices):
        parser.error('A public DMG requires --identity, --notary-profile, and --dependency-notices. Use --unsigned for local development.')
    if args.notary_profile and not args.identity:
        parser.error('--notary-profile also requires --identity.')
    if args.unsigned and (args.identity or args.notary_profile):
        parser.error('Choose either --unsigned or Developer ID signing and notarization.')
    if args.dependency_notices and (not args.dependency_notices.is_dir() or
                                   not any(p.is_file() for p in args.dependency_notices.rglob('*'))):
        parser.error('--dependency-notices must contain the dependency copyright and license texts.')
    for program in ('cmake', 'ctest', 'sips', 'iconutil', 'otool', 'lipo', 'hdiutil', 'codesign', 'xcrun'):
        if not shutil.which(program):
            parser.error(f'Missing macOS packaging tool: {program}')
    git_args = ['git', '-c', f'safe.directory={SOURCE}', '-C', str(SOURCE)]
    dirty = bool(output(*git_args, 'status', '--porcelain'))
    if dirty and not args.allow_dirty:
        parser.error('Commit the source first, or use --allow-dirty for a local development build.')
    build = args.build_dir.resolve()
    destination = args.output_dir.resolve()
    build.mkdir(parents=True, exist_ok=True)
    destination.mkdir(parents=True, exist_ok=True)
    iconset = build / 'GPView.iconset'
    iconset.mkdir(exist_ok=True)
    for size in (16, 32, 128, 256, 512):
        for scale in (1, 2):
            pixels = size * scale
            suffix = '@2x' if scale == 2 else ''
            run('sips', '-z', pixels, pixels, SOURCE / 'packaging/icons/gpview-1024.png',
                '--out', iconset / f'icon_{size}x{size}{suffix}.png', stdout=subprocess.DEVNULL)
    icon = build / 'GPView.icns'
    run('iconutil', '-c', 'icns', iconset, '-o', icon)
    command = ['cmake', '-S', str(SOURCE), '-B', str(build), '-DCMAKE_BUILD_TYPE=Release',
               '-DGPVIEW_BUILD_DESKTOP=ON', '-DGPVIEW_BUILD_DYNAMICS=OFF', '-DBUILD_TESTING=ON',
               '-DGPVIEW_BUNDLE_DEPENDENCIES=ON', f'-DGPVIEW_MACOS_ICON={icon}',
               f'-DCMAKE_OSX_ARCHITECTURES={args.arch}']
    if shutil.which('brew'):
        brew_prefix = Path(output('brew', '--prefix'))
        command.append('-DCMAKE_PREFIX_PATH=' + str(brew_prefix))
        # OpenBLAS/Armadillo also need GCC's Fortran runtime libraries. These
        # live below lib/gcc/<version>, outside Homebrew's top-level lib path.
        gcc_prefix = brew_prefix / 'opt/gcc'
        runtime_dirs = sorted({str(path.parent) for path in gcc_prefix.rglob('*.dylib')})
        if runtime_dirs:
            command.append('-DGPVIEW_BUNDLE_SEARCH_DIRS=' + ';'.join(runtime_dirs))
    run(*command)
    run('cmake', '--build', build, '--parallel', args.jobs)
    run('ctest', '--test-dir', build, '--output-on-failure')
    version = re.search(r'^CMAKE_PROJECT_VERSION:STATIC=(.+)$', (build / 'CMakeCache.txt').read_text(), re.M)[1]
    with tempfile.TemporaryDirectory(prefix='gpview-macos-', dir=destination) as temporary:
        stage = Path(temporary)
        run('cmake', '--install', build, '--prefix', stage)
        app = stage / 'GPView.app'
        resources = app / 'Contents/Resources'
        shutil.copytree(SOURCE / 'examples', resources / 'examples')
        if args.dependency_notices:
            shutil.copytree(args.dependency_notices, resources / 'licenses/dependencies')
        binaries, minimum_macos = validate_dependencies(app, args.arch)
        metadata = {'project': 'GPView', 'version': version, 'license': 'Apache-2.0',
                    'commit': output(*git_args, 'rev-parse', 'HEAD'), 'dirty_source': dirty,
                    'architecture': args.arch, 'minimum_macos': minimum_macos,
                    'developer_id_signed': bool(args.identity), 'notarization_requested': bool(args.notary_profile)}
        (resources / 'BUILD-INFO.json').write_text(json.dumps(metadata, indent=2) + '\n')
        identity = args.identity or '-'
        nested_bundles = [path for path in app.rglob('*') if path.is_dir() and
                          not path.is_symlink() and path.suffix in ('.framework', '.app', '.xpc', '.bundle')]
        # codesign treats the main executable as its enclosing app. Sign the
        # dependencies first, then sign the complete app (including its main).
        main_executable = app / 'Contents/MacOS/GPView'
        nested_code = [binary for binary in binaries if binary != main_executable]
        for binary in sorted(nested_code + nested_bundles, key=lambda path: len(path.parts), reverse=True):
            command = ['codesign', '--force', '--sign', identity]
            if args.identity:
                command += ['--timestamp', '--options', 'runtime']
            run(*command, binary)
        command = ['codesign', '--force', '--sign', identity]
        if args.identity:
            command += ['--timestamp', '--options', 'runtime']
        run(*command, app)
        run('codesign', '--verify', '--deep', '--strict', '--verbose=2', app)
        run(app / 'Contents/MacOS/GPView', '--smoke-test', stage / 'render-check.png', timeout=120)
        (stage / 'render-check.png').unlink()
        (stage / 'Applications').symlink_to('/Applications')
        suffix = '-unsigned' if args.unsigned else ''
        dmg = destination / f'GPView-{version}-macos-{args.arch}{suffix}.dmg'
        run('hdiutil', 'create', '-volname', 'GPView', '-srcfolder', stage,
            '-format', 'UDZO', '-ov', dmg)
        if args.identity:
            run('codesign', '--force', '--timestamp', '--sign', args.identity, dmg)
        if args.notary_profile:
            run('xcrun', 'notarytool', 'submit', dmg, '--keychain-profile', args.notary_profile, '--wait')
            run('xcrun', 'stapler', 'staple', dmg)
            run('xcrun', 'stapler', 'validate', dmg)
        run('hdiutil', 'verify', dmg)
        (destination / (dmg.name + '.sha256')).write_text(f'{sha256(dmg)}  {dmg.name}\n')
        print(dmg)


if __name__ == '__main__':
    main()
