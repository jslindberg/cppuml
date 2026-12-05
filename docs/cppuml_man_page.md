# `cppuml` CLI Reference

## Synopsis

```sh
cppuml -p <build-dir> [options] <source0> [... <sourceN>]
cppuml [non-positional-options] <filenames...> -- <clang-options...>
```

## Description

`cppuml` analyzes C++ translation units with Clang and emits PlantUML text describing requested structural or behavioral views.

Use `-p` to read compiler commands from `compile_commands.json` in the build directory. Pass source files listed in that database. The `--` form supplies compiler arguments directly.

## Core Diagram Options

- `--diagram=class`
- `--diagram=sequence`
- `--diagram=ancestor`
- `--diagram=descendant`
- `--diagram=parentchild`

Select one mode for the shared `--output` file. These modes use the values supplied by `--classes` and, for sequence diagrams, `--functions`. Use the named output options below to generate several diagrams in one invocation.

## Target Selection

- `--classes=<class list>`
  - Fully-qualified classes to include in full detail in every requested diagram.
- `--functions=<function list>`
  - Fully-qualified functions to include in sequence diagrams.
- `--class=<filename>=<class list>`
  - Write a class diagram directly to a named output file.
- `--sequence=<filename>=<function list>`
  - Write a sequence diagram directly to a named output file.
- `--ancestor=<filename>=<class list>`
- `--descendant=<filename>=<class list>`
- `--parentchild=<filename>=<class list>`

## Output and Filtering

- `--output=<filename>`
- `--hide-dependencies`
  - Only draw associations and stronger relationships.
- `--public-only`
  - Restrict the members shown in class diagrams to public members.
- `--public-only-abstractness`
  - Count only public concrete methods when distinguishing abstract classes from interfaces.
- `--skip-std-objects`
  - Skip calls to standard-library classes, free functions, and operators in sequence diagrams. Omit simple dependencies on standard-library classes in class diagrams.
- `--max-descent=<n>`
  - Limit the call tree in a sequence diagram to n calls removed from the found function.
- `--no-draw-function=<fully-qualified function name>`
  - Suppress sequence calls that match a fully qualified name prefix.
- `--no-descend-function=<fully-qualified function name>`
  - Show matching calls and omit their bodies. Matching uses fully qualified name prefixes.

## Comment and Location Controls

- `--draw-comments`
- `--include-location-comments`
- `--include-call-location-comments`
- `--include-block-location-comments`
- `--include-typedef-comments`
- `--comment-flag=<marker>`
- `--elide-instructions`
- `--canonicalize-locations`
- `--file-only-locations`
- `--omit-location-line`

## Export Presentation Controls

- `--draw-packages`
  - Show namespaces by drawing classes inside UML packages. The CLI defaults to qualified class names.
- `--draw-fully-qualified-names`
  - Show namespaces by drawing fully-qualified names for classes.
- `--simple-types`
  - Write only the simple, unqualified name for attribute types.
- `--complex-types`
  - Write fully-qualified names for attribute types.
- `--draw_std`
  - Draw classes from the C++ standard library namespace in class diagrams.
- `--draw-gnu-cxx`
  - Draw classes from the gnu-cxx namespace in class diagrams.
- `--generalization-visibility=<none|nonpublic|all>`
  - Draw stereotypes on generalization relationships.
- `--utility-pseudoclass=<name>`
  - Set an alternate name for the utility pseudoclass containing non-class functions.
- `--operator-pseudoclass=<name>`
  - Set an alternate name for the operator function pseudoclass.
- `--enable-autonumber`
  - Turn on autonumbering in sequence diagrams.
- `--scale-diagram=<0..1>`
  - Set a scale factor for the diagram.
- `--simple-sequence-objects`
  - Draw simple names for the objects in sequence diagrams.
- `--sequence-object-templates`
  - Draw template parameters on objects in sequence diagrams.
- `--qualify-expr-callees`
  - Use receiver-qualified member-call spellings in retained expressions, including class initializers and sequence guards.
- `--operation-templates`
  - Draw template parameters on operation signatures in structural diagrams and sequence messages.
- `--operation-parameters`
  - Draw function parameter types on operation signatures.
- `--operation-names`
  - Include parameter names when parameter display is enabled.
- `--operation-qualify-parameters`
  - Use fully qualified parameter types when parameter display is enabled.

## Embedded Directives

Comment directives apply to the declaration to which the comment is attached. Put a directive after the marker in a leading comment. Common directives include:

- `draw class`
- `draw function`
- `draw comments`
- `draw location comments`
- `draw typedef comments`
- `draw packages`
- `draw fully qualified names`
- `simple types`
- `complex types`
- `public only`
- `public only abstractness`
- `no draw function`
- `no descend function`

The marker string defaults to `<>->` and can be changed with `--comment-flag`.

## Example

```sh
./build-macos/cppuml \
  --class=coordinator.puml=testbed::sequences::Coordinator \
  --sequence=coordinator_sequence.puml=testbed::entry::run_all \
  --draw-comments \
  tests/parser_fixture.cpp -- -I tests -std=gnu++2b -fparse-all-comments
```

## Notes

- The CLI help output from `cppuml --help` is the source of truth for the currently compiled option set.
- This document is intended as a contributor-friendly reference, not a generated man page.
