# Build and Installation

## Supported Environment

`cppuml` currently targets:

- macOS
- Linux
- CMake 3.28+
- LLVM 21 / Clang 21
- C++23

The repository ships CMake presets that point at the expected LLVM and Clang CMake package locations for each supported platform.

## macOS

The `macos` preset is configured for the common Homebrew LLVM 21 layout. On different machines, the prefix may be one of:

- `/usr/local/opt/llvm@21/lib/cmake`
- `/opt/homebrew/opt/llvm@21/lib/cmake`

Build with:

```sh
cmake --preset macos
cmake --build --preset macos
```

The executable will be written to:

```text
build-macos/cppuml
```

## Linux

The `linux` preset expects LLVM 21 under:

- `/usr/lib/llvm-21/lib/cmake`

Build with:

```sh
cmake --preset linux
cmake --build --preset linux
```

The executable will be written to:

```text
build-linux/cppuml
```

## Running Tests

After building, run the regression suite with:

```sh
ctest --test-dir build-macos --output-on-failure
```

or:

```sh
ctest --test-dir build-linux --output-on-failure
```

You can also run the fixture script directly:

```sh
./tests/test_diagrams.sh
```

## Common Setup Problems

- If CMake cannot find LLVM or Clang, verify that the preset paths match your local installation.
- If the binary builds but the test script cannot locate it, pass an explicit binary path:

```sh
./tests/test_diagrams.sh --cppuml-bin=/absolute/path/to/cppuml
```

- If you maintain LLVM in a different location, copy a preset and adapt `CMAKE_PREFIX_PATH`, `LLVM_DIR`, and `Clang_DIR`.
