# Build and Installation

## Supported Environment

`cppuml` currently targets:

- macOS
- Linux
- CMake 3.28+
- LLVM 21 / Clang 21
- C++23

The repository ships CMake presets that select the platform's LLVM 21 compilers and CMake packages. Both presets generate `compile_commands.json` in the build directory for use with `cppuml -p <build-dir>`.

## macOS

The `macos` preset uses Homebrew LLVM 21 under `/opt/homebrew/opt/llvm@21`. It selects `bin/clang` and `bin/clang++` there and finds the CMake packages under `lib/cmake`.

If `brew --prefix llvm@21` reports a different path, such as `/usr/local/opt/llvm@21`, use that prefix for both the compilers and the CMake packages.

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

The `linux` preset uses `/usr/bin/clang-21` and `/usr/bin/clang++-21` and looks for the LLVM and Clang CMake packages under `/usr/lib/llvm-21/lib/cmake`.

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

Configuring with `BUILD_TESTING` enabled requires a Python 3 interpreter for the CLI regression tests.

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

- If CMake cannot find LLVM or Clang, adapt `CMAKE_PREFIX_PATH`, `LLVM_DIR`, `Clang_DIR`, `CMAKE_C_COMPILER`, and `CMAKE_CXX_COMPILER` in a local preset.
- If `cppuml` cannot find system headers on macOS, check that `xcrun --show-sdk-path` returns the active SDK and that the compiler in `compile_commands.json` is available. When the SDK lookup succeeds, `cppuml` supplies a missing `-isysroot` and queries the compiler for a missing `-resource-dir`. Explicit values take precedence.
- If the binary builds but the test script cannot locate it, pass an explicit binary path:

```sh
./tests/test_diagrams.sh --cppuml-bin=/absolute/path/to/cppuml
```
