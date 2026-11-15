# Changelog

All notable changes to this project will be documented in this file.

The format is based on Keep a Changelog.

## [Unreleased]

### Fixed
- Corrected expression text for overloaded operators, including prefix/postfix forms, call operators, and subscripts. Removed unmatched closing parentheses from operator and user-defined literal expressions.

## [Released]

### Added
- Public GitHub-facing repository documentation, contribution guidance, security policy, and community files.
- Curated `docs/` entry points for build, usage, architecture, and troubleshooting.
- `examples/` with minimal runnable sample inputs.
- CTest integration for the fixture-based regression suite.
- GitHub Actions CI for macOS and Linux builds.

### Changed
- Promoted the shell-based regression workflow into the documented test entrypoint.
- Expanded `.gitignore` for build artifacts, generated outputs, and editor junk.

### Notes
- The first release represents the public open-source baseline rather than a backfilled internal release history.
