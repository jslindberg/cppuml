# Contributing to `cppuml`

Thanks for your interest in contributing.

## Before You Start

- Read the [README](README.md) for the supported build and test workflow.
- Check the [security policy](SECURITY.md) before reporting vulnerabilities.
- Prefer opening an issue before large design changes so the direction can be discussed first.

## Development Environment

Current supported contributor workflow:

- CMake 3.28+
- LLVM 21 and Clang 21 development packages
- C++23 compiler
- macOS or Linux

Preset-driven builds are the default:

```sh
cmake --preset macos
cmake --build --preset macos
ctest --test-dir build-macos --output-on-failure
```

Or on Linux:

```sh
cmake --preset linux
cmake --build --preset linux
ctest --test-dir build-linux --output-on-failure
```

You can also run the fixture script directly:

```sh
./tests/test_diagrams.sh
```

## Coding Expectations

- Stay consistent with the existing codebase style and naming.
- Prefer small, focused changes over broad incidental refactors.
- Keep platform-specific behavior explicit in scripts and docs.
- Update tests or expected outputs when behavior intentionally changes.
- Update docs when CLI behavior, build requirements, or contributor workflows change.

## Pull Request Workflow

1. Create a topic branch.
2. Make the smallest coherent change you can.
3. Build the project and run the regression tests locally.
4. Include documentation updates for user-visible workflow or output changes.
5. Open a pull request with a summary of behavior changes, test coverage, and follow-up risks if any.

## Regression Outputs

The fixture regression suite compares generated PlantUML text against checked-in expected outputs under `tests/expected/`.

If you intentionally change diagram generation behavior:

1. rebuild `cppuml`
2. run `./tests/test_diagrams.sh --output-dir=/tmp/cppuml-fixture`
3. inspect the diff carefully
4. update the expected files only when the new behavior is correct and intended

## Documentation Contributions

The public documentation entry points are:

- `README.md`
- `docs/build.md`
- `docs/usage.md`
- `docs/architecture.md`
- `docs/faq.md`
- `docs/cppuml_man_page.md`

If you add deeper internal notes, avoid treating them as newcomer-facing docs unless they are intentionally curated for that audience.

## Configuration changes

Keep new reusable options in `UMLConfig::Settings` with their defaults and public
accessors. Use `processCPPUMLArguments(UMLConfig &)` for CLI population, and pass
that same configuration to the parser. Do not create temporary configurations to
read another object's settings. Do not add a second application option schema or
a manual settings-copy list.

Store model-derived metadata in `UMLAnalysisContext`, and keep Clang pointer
caches scoped to a translation unit. See [configuration ownership](docs/architecture.md#configuration-and-analysis-ownership)
for lifetimes and settings-only copy semantics. Extend
`tests/configuration_ownership.cpp` when introducing new state or changing its
lifetime; run it alongside the interaction ownership and PlantUML fixture tests.
