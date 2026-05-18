# Usage Guide

## Command Shape

`cppuml` follows the standard Clang tooling split between source inputs and compiler arguments:

```sh
cppuml [options] <source0> [... <sourceN>] -- <clang-options>
```

Everything after `--` is forwarded as compiler context for parsing the supplied source files.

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

## Embedded Comment Directives

`cppuml` can also consume specially formatted comment directives attached to classes or functions. These local directives let you adjust what is drawn without forcing every decision through the command line.

See the [CLI reference](cppuml_man_page.md) for the currently documented directives.

## Output Model

- `.txt` output is the primary artifact.
- The output is PlantUML source that you can render using the tools available at [PlantUML](https://plantuml.com/).
- Checked-in regression expectations use PlantUML text rather than image snapshots to keep review practical.

## Where to Look Next

- [CLI reference](cppuml_man_page.md)
- [Architecture overview](architecture.md)
- [Examples](../examples/README.md)
