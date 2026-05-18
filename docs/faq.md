# FAQ and Troubleshooting

## Why does `cppuml` need Clang arguments after `--`?

Because it uses Clang tooling to parse real C++ source. The tool needs include paths, language mode, and other compilation context to reconstruct the code accurately.

## Why are the outputs text files instead of images?

The primary product is PlantUML source. That makes generated results easy to diff, review, test, and commit. Rendered images are optional downstream artifacts.

## Why does CMake fail to find LLVM or Clang?

The bundled presets assume specific installation paths for LLVM 21 and Clang 21. If your installation differs, adjust:

- `CMAKE_PREFIX_PATH`
- `LLVM_DIR`
- `Clang_DIR`

## Why are sequence diagrams noisy?

That is a common problem for reverse-engineered behavioral diagrams. Use filtering flags such as:

- `--max-descent`
- `--no-draw-function`
- `--no-descend-function`
- `--skip-std-objects`
- `--xclass`

## How do I update the expected regression outputs?

Only update them when the behavior change is intentional.

Recommended workflow:

1. build `cppuml`
2. run `./tests/test_diagrams.sh --output-dir=/tmp/cppuml-fixture`
3. inspect differences carefully
4. copy approved outputs into `tests/expected/`

## Are all files in `docs/` user documentation?

No. Some files are curated public docs, and some are generated reference artifacts or internal planning notes. Start with [docs/README.md](README.md) for the intended public path.
