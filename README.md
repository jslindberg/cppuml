# cppuml

`cppuml` is a Clang-based command-line tool that reverse-engineers C++ source code into PlantUML text.

It's purpose is to support at least two use cases:  automatic documentation of the code, and insight into code structure for reverse-engineering tasks.  It is designed to produce multiple types of highly-configurable diagrams.  It produces class diagrams that show the basic structure of code or highly detailed views.  It also has an three inheritance-focused specializations of class diagrams.  It generates dynamic views of the code through sequence diagrams of selected functions that descend to arbitrary function call depths while detecting recursion.  The tool operates by using Clang to generate and abstract syntax tree, walking the AST to transform relevant content into a fully-realized implementation of the UML metamodel, then directly converting the UML model into PlantUML syntax.

`cppuml` is accompanied by an [in-depth tutorial series](docs/tutorials/toc.md) covering tools, architecture, design and implementation choices.

## What It Generates

- Class diagrams showing an arbitrary level of detail of selected classes and all of their dependencies
- Sequence diagrams of selected functions to an arbitrary call depth
- Three forms of inheritance diagrams
  - Ancestor diagrams, only the parents of selected classes
  - Descendant diagrams, only the children of selected classes
  - Parent/child inheritance diagrams, all of the inheritance relations of selected classes

The output is PlantUML source in `.txt` files. The tool is most effectively used in a dynamic process by running the PlantUML executable pointed at the cppuml output directory.  PlantUML will then automatically regenerate the final diagrams as their source is updated.

## Requirements

- CMake 3.28 or newer
- A C++23-capable toolchain
- LLVM 21 and Clang 21 development packages
- Python 3 when configuring with tests enabled
- Tested on macOS and Linux. The executable's external library dependencies are LLVM and Clang.

The repository currently ships CMake presets for:

- `macos`
- `linux`

## Quick Start

### macOS

```sh
cmake --preset macos
cmake --build --preset macos
./build-macos/cppuml --help
ctest --test-dir build-macos --output-on-failure
```

### Linux

```sh
cmake --preset linux
cmake --build --preset linux
./build-linux/cppuml --help
ctest --test-dir build-linux --output-on-failure
```

## Basic Usage

Pass `-p` with the build directory for a project that provides `compile_commands.json`. For a standalone input, supply compiler flags after `--`.

```sh
cppuml -p <build-dir> [options] <source0> [... <sourceN>]
cppuml [options] <source0> [... <sourceN>] -- <clang-options>
```

Generate a class diagram from the bundled fixture:

```sh
./build-macos/cppuml \
  --diagram=class \
  --classes=testbed::core::PublicEngine,testbed::relations::Aggregator \
  --output=public_engine.txt \
  tests/parser_fixture.cpp -- -I tests -std=gnu++2b -fparse-all-comments
```

Generate both class and sequence output from the same input:

```sh
./build-macos/cppuml \
  --class=coordinator.txt=testbed::sequences::Coordinator \
  --sequence=coordinator_sequence.txt=testbed::entry::run_all \
  tests/parser_fixture.cpp -- -I tests -std=gnu++2b -fparse-all-comments
```

On Linux, replace `./build-macos/cppuml` with `./build-linux/cppuml`.

## Tests

The main regression test suite generates PlantUML from the fixture in `tests/` and compares the output with checked-in expected files.

Run it through CTest:

```sh
ctest --test-dir build-macos --output-on-failure
```

Or run the fixture script directly:

```sh
./tests/test_diagrams.sh
```

## Documentation Map

- [Build and installation notes](docs/build.md)
- [Usage guide](docs/usage.md)
- [Architecture overview](docs/architecture.md)
- [CLI reference](docs/cppuml_man_page.md)
- [Advanced CLI notes](docs/advanced-cli-notes.md)
- [FAQ and troubleshooting](docs/faq.md)
- [Examples](examples/README.md)
- [Docs index](docs/README.md)
- [Tutorial Series](docs/tutorials/toc.md)

## Note on AI Usage

Starting with commit `f946bab7587adb4a0823830a284adb61270ab775`, AI tools were used to assist with debugging, feature improvements, and drafting most of the routine Markdown documentation in `docs/`. [Starting commit](https://github.com/jslindberg/cppuml/commit/f946bab7587adb4a0823830a284adb61270ab775)

## License

`cppuml` is licensed under the GNU Lesser General Public License v3.0 or later. See [LICENSE](LICENSE).
