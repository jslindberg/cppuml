# `cppuml` CLI Reference

## Synopsis

```sh
cppuml [non-positional-options] <filenames...> -- <clang-options...>
```

## Description

`cppuml` analyzes C++ translation units with Clang and emits PlantUML text describing requested structural or behavioral views.

## Core Diagram Options

- `--diagram=class`
- `--diagram=sequence`
- `--diagram=ancestor`
- `--diagram=descendant`
- `--diagram=parentchild`

These modes use the values supplied by `--classes` and, for sequence diagrams, `--functions`.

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
- `--xclass=<class list>`
  - Exclude fully-qualified classes from all diagrams.
- `--hide-dependencies`
  - Only draw associations and stronger relationships.
- `--public-only`
  - Only draw public members of classes.
- `--skip-std-objects`
  - Exclude calls to objects defined in the C++ standard library namespace from sequence diagrams.
- `--max-descent=<n>`
  - Limit the call tree in a sequence diagram to n calls removed from the found function.
- `--no-draw-function=<fully-qualified function name>`
  - Do not draw the named function in sequence diagrams.
- `--no-descend-function=<fully-qualified function name>`
  - Do not descend into the named function.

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
  - Show namespaces by drawing classes inside of UML packages.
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
- `--operation-templates`
  - Draw template parameters on messages in sequence diagrams.
- `--operation-parameters`
  - Draw function parameters on messages in sequence diagrams.
- `--operation-names`
  - Draw names on function parameters on messages in sequence diagrams.
- `--operation-qualify-parameters`
  - Use fully-qualified names on function parameters on messages in sequence diagrams.

## Embedded Directives

Special comment-based directives can be attached to classes or functions to affect local diagram behavior. Each directive below appears on a line by itself preceded by the comment flag and applies only to the element below the comment.  Common examples include:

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

The marker string defaults to `<>->` and can be changed with `--comment-flag`.

## Example

```sh
./build-macos/cppuml \
  --diagram=class \
  --diagram=sequence \
  --classes=testbed::sequences::Coordinator \
  --functions=testbed::entry::run_all \
  --draw-comments \
  --output=coordinator.txt \
  tests/parser_fixture.cpp -- -I tests -std=gnu++2b -fparse-all-comments
```

## Notes

- The CLI help output from `cppuml --help` is the source of truth for the currently compiled option set.
- This document is intended as a contributor-friendly reference, not a generated man page.
