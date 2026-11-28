# Contributing to GPView

The current priority is to maintain the restored C++ build while preserving its scientific calculations. Read the [source map](docs/ARCHITECTURE.md) and [build guide](docs/BUILDING.md) before making changes.

## Scope of changes

Do not add `.github/workflows/` or create bot-authored publication commits. Build and package locally on native hosts. Commit and push authorized changes directly to `main` using the existing Git identity.

Keep dependency updates and user interface changes separate from numerical code. Preserve numerical formulas, constants, algorithms, and conventions unless a numerical change is explicitly requested and reviewed. Preserve existing author credits and Apache-2.0 identifiers. Contributions are provided under the Apache License, Version 2.0. New external code or assets need an identified source and license; see [licensing information](docs/LICENSING.md).

Use a separate build directory and keep generated project files, local parameter overrides, credentials, and private molecular data out of commits.

## Reporting a build problem

Include the operating system, compiler and CMake versions, dependency versions, exact configure and build commands, and the first relevant error with its surrounding output. Report whether the desktop application or Linux dynamics workflow was selected.

## Verifying a change

For build changes, record the clean configure and compile result and the dependency versions used. For interface changes, describe the affected workflow and check it in a graphical session. For numerical changes, provide a small redistributable input, units, expected output, comparison method, and tolerances. Compilation alone does not validate scientific results.

Run `ctest --test-dir build --output-on-failure`. The current checks cover scalar cube operations and geometry, command-line behavior, PNG/JPEG movie export, and dynamics parameter parsing. For Linux release changes, run the installed-package verifier described in [releasing](docs/RELEASING.md). Use the desktop smoke command in the build guide to check rendering locally. These checks do not replace the original scientific validation or cover every GUI workflow. State exactly what was checked in a contribution.
