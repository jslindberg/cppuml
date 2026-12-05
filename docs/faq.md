# FAQ and Troubleshooting

## How do I supply compilation context to `cppuml`?

Use `-p <build-dir>` for a translation unit listed in the build's `compile_commands.json`. For standalone inputs, pass include paths, the language standard, and other compiler arguments after `--`. [Usage guide](usage.md#command-shape)

## Why are the outputs text files instead of images?

The primary product is PlantUML source. That makes generated results easy to diff, review, test, and commit. Rendered images are optional downstream artifacts.

## Why does CMake fail to find LLVM or Clang?

The bundled presets assume specific installation paths for LLVM 21 and Clang 21. If your installation differs, adjust:

- `CMAKE_PREFIX_PATH`
- `LLVM_DIR`
- `Clang_DIR`
- `CMAKE_C_COMPILER`
- `CMAKE_CXX_COMPILER`

## Why are sequence diagrams noisy?

That is a common problem for reverse-engineered behavioral diagrams. Use filtering flags such as:

- `--max-descent`
- `--no-draw-function`
- `--no-descend-function`
- `--skip-std-objects`
- `--ignore-macro`

## How do I update the expected regression outputs?

Only update them when the behavior change is intentional.

Recommended workflow:

1. build `cppuml`
2. run `./tests/test_diagrams.sh --output-dir=/tmp/cppuml-fixture`
3. inspect differences carefully
4. copy approved outputs into `tests/expected/`

`test_diagrams.sh` generates the shell fixture outputs. The separate `expression_cli_regression` CTest generates the four `expression_*` snapshots under the build directory's `expression-output/`. Review those files separately when expression rendering changes. The C++ model tests use assertions, so changes to their expectations belong in the corresponding test source.

## Are all files in `docs/` user documentation?

No. Some files are curated public docs, and some are generated reference artifacts or internal planning notes. Start with [docs/README.md](README.md) for the intended public path.
