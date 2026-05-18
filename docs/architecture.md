# Architecture Overview

`cppuml` is organized as a three-stage pipeline:

1. Parse C++ with Clang tooling.
2. Lift discovered semantics into UML model by walking the Clang abstract syntax tree (AST).
3. Export PlantUML text for one or more diagram styles.

## Major Components

### CLI and orchestration

- [`src/main.cpp`](/Users/jsl/Projects/cppuml/cppuml/src/main.cpp) defines the CLI surface.
- It configures Clang tooling, applies option policy, and kicks off parsing and export.

### Parser layer

- `TreeParser*` files traverse the Clang AST and translate declarations, types, operations, expressions, comments, and control flow into UML structures based on a complete definition of the UML metamodel.
- This layer is responsible for handling real-world C++ complexity such as templates, nested types, inheritance, and function-body-driven sequence semantics.

### Intermediate model

- `support/UMLMetamodel/` provides the model objects used as the semantic bridge between parsing and exporting.
- This separation keeps the exporter from depending directly on AST details and facilitates future output generation.

### Export layer

- `PlantUMLExporter` and related helpers project the intermediate model into PlantUML text.
- Different command-line modes select different slices of the model to render.

## Why This Structure Exists

The tool does not treat UML as a string-formatting target. Instead, it builds a reusable semantic representation that can support multiple diagram modes, richer filtering rules and future output formats..

That split is what makes it possible to:

- share parser work across diagram styles
- add export options without re-parsing

## Tests as Architecture Documentation

The explicit fixture in `tests/` is also part of the project’s documentation story:

- it exercises inheritance, templates, comments, operators, relationships, and sequence behavior
- it acts as a compact, repeatable source of expected PlantUML output

For a hands-on starting point, read [examples/README.md](../examples/README.md) and `tests/test_diagrams.sh`.
