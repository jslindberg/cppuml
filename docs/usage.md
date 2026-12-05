# Usage Guide

## Command Shape

Use `-p` with a build directory containing `compile_commands.json` and pass a translation unit listed in the database.

```sh
cppuml -p <build-dir> [options] <source0> [... <sourceN>]
```

For a standalone source file, supply the compiler arguments after `--`.

```sh
cppuml [options] <source0> [... <sourceN>] -- <clang-options>
```

The arguments after `--` supply the include paths, language mode, and other compiler context for parsing the source files.

## Most Common Workflow

1. Build `cppuml`.
2. Choose a diagram mode.
3. Supply one or more fully-qualified classes or functions.
4. Point `cppuml` at a translation unit that can see the declarations you care about.
5. Write the PlantUML output to a file.

## Example: Class Diagram

```sh
./build-macos/cppuml \
  --diagram=class \
  --classes=testbed::core::PublicEngine,testbed::relations::Aggregator \
  --draw-comments \
  --include-location-comments \
  --output=class_example.txt \
  tests/parser_fixture.cpp -- -I tests -std=gnu++2b -fparse-all-comments
```

After configuring the macOS preset, you can diagram `cppuml` itself using the compiler arguments recorded for a project source file.

```sh
./build-macos/cppuml -p build-macos \
  --diagram=class --classes=UMLConfig --output=uml_config.puml \
  src/UMLConfig.cpp
```

For the Linux preset, use `build-linux` for the executable and database directory.

## Example: Sequence Diagram

```sh
./build-macos/cppuml \
  --diagram=sequence \
  --classes=testbed::sequences::Coordinator \
  --functions=testbed::entry::run_all \
  --enable-autonumber \
  --output=sequence_example.txt \
  tests/parser_fixture.cpp -- -I tests -std=gnu++2b -fparse-all-comments
```

An eligible virtual call appears as a PlantUML `alt` block with one branch per distinct implementation found in the analyzed translation units. If the parser finds no implementation, it emits a `virtual call target unresolved` branch. An explicitly qualified base call such as `ptr->Base::run()` appears as an ordinary call.

## Embedded Comment Directives

`cppuml` can also consume specially formatted comment directives attached to classes or functions. These local directives let you adjust what is drawn without forcing every decision through the command line.

See the [CLI reference](cppuml_man_page.md) for the currently documented directives.

## Output Model

- The output is PlantUML source. Use `.puml` to identify it as PlantUML or `.txt` to follow the regression fixtures' convention. [PlantUML rendering tools](https://plantuml.com/)
- Checked-in regression expectations use PlantUML text rather than image snapshots to keep review practical.

## Where to Look Next

- [CLI reference](cppuml_man_page.md)
- [Architecture overview](architecture.md)
- [Examples](../examples/README.md)
