#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Build a relocatable Linux application with dependency notices and checksums."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import platform
import re
import shutil
import subprocess
import tarfile
import tempfile

SOURCE = Path(__file__).resolve().parents[1]


def run(*args, **kwargs):
    subprocess.run([str(arg) for arg in args], check=True, **kwargs)


def output(*args):
    return subprocess.check_output([str(arg) for arg in args], text=True).strip()


def git(*args):
    return output("git", "-c", f"safe.directory={SOURCE}", "-C", SOURCE, *args)


def checksum(path):
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def library_notices(appdir, metadata):
    cache = {}
    for line in output("ldconfig", "-p").splitlines():
        match = re.match(r"\s*(\S+) .* => (\S+)", line)
        if match:
            cache.setdefault(match[1], Path(match[2]))
    notices = appdir / "usr/share/licenses/dependencies"
    notices.mkdir(parents=True)
    libraries = []
    for library in sorted((appdir / "usr/lib").glob("*.so*")):
        if not library.is_file() or library.is_symlink():
            continue
        original = cache.get(library.name)
        if original is None:
            raise RuntimeError(f"Cannot identify the original dependency: {library.name}")
        candidates = {str(original), str(original.resolve())}
        for path in list(candidates):
            if path.startswith("/lib/"):
                candidates.add("/usr" + path)
            elif path.startswith("/usr/lib/"):
                candidates.add(path[4:])
        package = None
        for candidate in candidates:
            query = subprocess.run(["dpkg-query", "-S", candidate], text=True,
                                   capture_output=True)
            if query.returncode == 0:
                package = query.stdout.splitlines()[0].rsplit(": ", 1)[0]
                break
        if package is None:
            raise RuntimeError(f"Cannot identify a license owner for {library.name}")
        details = output("dpkg-query", "-W", "-f=${binary:Package}\\t${Version}\\t${source:Package}\\t${source:Version}", package).split("\t")
        package_name = package.split(":")[0]
        copyright_file = Path("/usr/share/doc") / package_name / "copyright"
        if not copyright_file.is_file():
            raise RuntimeError(f"Missing dependency copyright file: {package}")
        target = notices / package_name
        target.mkdir(exist_ok=True)
        shutil.copyfile(copyright_file, target / "copyright")
        libraries.append({"file": library.name, "sha256": checksum(library),
                          "package": details[0], "version": details[1],
                          "source_package": details[2], "source_version": details[3]})
    shutil.copytree("/usr/share/common-licenses", notices / "common")
    metadata["libraries"] = libraries
    metadata["dependency_source_location"] = "https://launchpad.net/ubuntu/+source/ (use source_package and source_version below)"
    (appdir / "BUILD-INFO.json").write_text(json.dumps(metadata, indent=2) + "\n")


def verify_bundle(appdir):
    for path in [appdir / "usr/bin/gpview", *(appdir / "usr/lib").glob("*.so*")]:
        if path.is_symlink() or not path.is_file():
            continue
        if path.read_bytes()[:4] != b"\x7fELF":
            continue
        rpath = output("patchelf", "--print-rpath", path)
        if any(part.startswith("/") for part in rpath.split(":")):
            raise RuntimeError(f"Nonrelocatable runtime path in {path.name}: {rpath}")
        versions = re.findall(r"GLIBC_(\d+)\.(\d+)", output("readelf", "--version-info", path))
        if versions and max((int(a), int(b)) for a, b in versions) > (2, 35):
            raise RuntimeError(f"{path.name} requires a newer glibc than Ubuntu 22.04")
    env = os.environ.copy()
    for name in ("LD_LIBRARY_PATH", "LD_PRELOAD", "PYTHONPATH"):
        env.pop(name, None)
    run(appdir / "AppRun", "--version", env=env)
    result = subprocess.run(["ldd", str(appdir / "usr/bin/gpview")], text=True,
                            capture_output=True, env=env, check=True)
    if "not found" in result.stdout:
        raise RuntimeError(result.stdout)
    for line in result.stdout.splitlines():
        match = re.match(r"\s*(lib(?:vtk|fltk|armadillo|blas|lapack|arpack|superlu|gfortran|quadmath)\S*) => (\S+)", line)
        if match and not Path(match[2]).resolve().is_relative_to(appdir.resolve()):
            raise RuntimeError(f"Unbundled application dependency: {line.strip()}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-dir", type=Path, default=SOURCE / "build-release-linux")
    parser.add_argument("--output-dir", type=Path, default=SOURCE / "dist")
    parser.add_argument("--linuxdeploy", type=Path, required=True)
    parser.add_argument("--jobs", type=int, default=2)
    parser.add_argument("--allow-dirty", action="store_true", help="Mark development packages as dirty; do not use for releases")
    args = parser.parse_args()
    if platform.system() != "Linux" or platform.machine() != "x86_64":
        parser.error("This packaging recipe targets Linux x86-64.")
    dirty = bool(git("status", "--porcelain"))
    if dirty and not args.allow_dirty:
        parser.error("Commit the source before packaging, or use --allow-dirty for a local development build.")
    for program in ("cmake", "ctest", "patchelf", "readelf", "dpkg-query", "ldconfig", "desktop-file-validate"):
        if not shutil.which(program):
            parser.error(f"Missing packaging tool: {program}")
    build = args.build_dir.resolve()
    destination = args.output_dir.resolve()
    destination.mkdir(parents=True, exist_ok=True)
    run("cmake", "-S", SOURCE, "-B", build, "-DCMAKE_BUILD_TYPE=Release",
        "-DGPVIEW_BUILD_DESKTOP=ON", "-DGPVIEW_BUILD_DYNAMICS=OFF", "-DBUILD_TESTING=ON",
        "-DCMAKE_INSTALL_PREFIX=/usr")
    run("cmake", "--build", build, "--parallel", str(args.jobs))
    run("ctest", "--test-dir", build, "--output-on-failure")
    cache = (build / "CMakeCache.txt").read_text()
    version = re.search(r"^CMAKE_PROJECT_VERSION:STATIC=(.+)$", cache, re.M)[1]
    name = f"GPView-{version}-linux-x86_64"
    metadata = {"project": "GPView", "version": version, "license": "Apache-2.0",
                "commit": git("rev-parse", "HEAD"), "dirty_source": dirty,
                "platform": "Linux x86-64", "glibc_baseline": "2.35",
                "build_os": Path("/etc/os-release").read_text(),
                "compiler": output("c++", "--version").splitlines()[0],
                "cmake": output("cmake", "--version").splitlines()[0],
                "linuxdeploy_sha256": checksum(args.linuxdeploy.resolve())}
    with tempfile.TemporaryDirectory(prefix="gpview-package-", dir=destination) as staging:
        appdir = Path(staging) / name
        env = os.environ.copy()
        env["DESTDIR"] = str(appdir)
        run("cmake", "--install", build, env=env)
        run("desktop-file-validate", appdir / "usr/share/applications/org.excitonresearch.gpview.desktop")
        deploy = args.linuxdeploy.resolve()
        run(deploy, "--appdir", appdir, "--executable", appdir / "usr/bin/gpview",
            "--desktop-file", SOURCE / "packaging/linux/org.excitonresearch.gpview.desktop",
            "--icon-file", SOURCE / "packaging/icons/gpview.png")
        # Keep the vendor-neutral GLVND dispatch libraries together. Mixing an
        # older libOpenGL with a newer host dispatcher crashes on Mesa 25.
        # GPU-specific drivers (including libGLX_mesa/NVIDIA) stay on the host.
        for library_name in ("libOpenGL.so.0", "libGLdispatch.so.0", "libGLX.so.0", "libGL.so.1"):
            original = Path("/usr/lib/x86_64-linux-gnu") / library_name
            if not original.is_file():
                raise RuntimeError(f"Install the GLVND runtime libraries: missing {library_name}")
            bundled = appdir / "usr/lib" / library_name
            shutil.copyfile(original, bundled)
            run("patchelf", "--set-rpath", "$ORIGIN", bundled)
        apprun = appdir / "AppRun"
        if apprun.is_symlink():
            apprun.unlink()
        apprun.write_text('''#!/bin/sh
set -eu
GPVIEW_APPDIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
export LD_LIBRARY_PATH="$GPVIEW_APPDIR/usr/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec "$GPVIEW_APPDIR/usr/bin/gpview" "$@"
''')
        apprun.chmod(0o755)
        shutil.copyfile(SOURCE / "packaging/icons/gpview.png", appdir / "gpview.png")
        (appdir / ".DirIcon").symlink_to("gpview.png")
        (appdir / "GPView").symlink_to("AppRun")
        shutil.copyfile(SOURCE / "packaging/linux/README.txt", appdir / "README.txt")
        examples = appdir / "examples"
        shutil.copytree(SOURCE / "examples", examples)
        library_notices(appdir, metadata)
        verify_bundle(appdir)
        archive = destination / f"{name}.tar.gz"
        with tarfile.open(archive, "w:gz") as stream:
            stream.add(appdir, arcname=name)
        env = os.environ.copy()
        env["LDAI_OUTPUT"] = str(destination / f"{name}.AppImage")
        plugin = deploy.parent / "linuxdeploy-plugin-appimage"
        if not plugin.is_file():
            raise RuntimeError("Use the extracted linuxdeploy AppImage, including its appimage plugin.")
        run(plugin, "--appdir", appdir, env=env)
    artifacts = [destination / f"{name}.AppImage", destination / f"{name}.tar.gz"]
    (destination / f"{name}.build-info.json").write_text(json.dumps(metadata, indent=2) + "\n")
    artifacts.append(destination / f"{name}.build-info.json")
    (destination / "SHA256SUMS").write_text("".join(f"{checksum(path)}  {path.name}\n" for path in artifacts))
    print("Packaged:")
    for path in artifacts:
        print(path)


if __name__ == "__main__":
    main()
