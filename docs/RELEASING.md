# GPView release preparation

The source is organized and the Linux builds and startup checks pass. This source snapshot includes build instructions and automated checks; a packaged binary release still needs broader workflow coverage and resolved release terms.

## Repository contents

- [x] Group desktop startup, controls, rendering, and Linux dynamics sources.
- [x] Keep generated build output out of Git.
- [x] Replace old installer instructions and private email contacts with current repository documentation.
- [x] Preserve author credits, scientific citation, and file-level license notices.
- [x] Add a source map, build notes, contribution guide, and citation metadata.
- [x] Build separate desktop and dynamics executables with discovered dependencies.
- [x] Verify desktop startup, molecule rendering, event processing, and PNG capture on Linux.
- [x] Add cube regression and input validation checks, plus Linux CI configuration.

## Before publication

- [ ] Reconcile the root MIT license with the imported GPL notices and confirm the intended terms for the source, current documentation, and application icon. See [licensing](LICENSING.md).
- [ ] Review the matplot attribution in `src/rendering/ContourPlot.h` and identify any incorporated code and applicable terms.
- [ ] Review the exact files and history to be published. `.local/` is an ignored local archive and must stay outside release archives as well as Git commits.
- [x] Document this as a source snapshot with a verified Linux toolchain and remaining runtime coverage limits.

## Before a supported binary release

- [x] Restore the desktop build with documented dependency versions.
- [ ] Verify each advertised platform and capture the configure, compile, and startup results.
- [ ] Test molecular input, cube display, plots, screenshots, and movie export.
- [ ] Run the established scientific validation cases on each dependency and platform configuration before distributing binary packages.
- [x] Add automated build checks and a scalar cube regression check using the verified configuration.
- [ ] Provide installation instructions for the resulting packages, including runtime data discovery.
