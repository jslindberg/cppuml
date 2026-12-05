# Architecture Overview

`cppuml` is organized as a three-stage pipeline:

1. Parse C++ with Clang tooling.
2. Lift discovered semantics into UML model by walking the Clang abstract syntax tree (AST).
3. Export PlantUML text for one or more diagram styles.

## Major Components

### CLI and orchestration

- [`src/main.cpp`](../src/main.cpp) defines the CLI surface.
- It configures Clang tooling, applies option policy, and kicks off parsing and export.

### Parser stage

- `TreeParser*` files traverse the Clang AST and translate declarations, types, operations, expressions, comments, and control flow into UML structures based on a complete definition of the UML metamodel.
- The parser resolves types and operations across translation units. Semantic identities distinguish namespaces, nested and local types, lambdas, enums, and overloads. The exporter uses those identities to keep related declarations and call endpoints together.

### Intermediate model

- `support/UMLMetamodel/` provides the model objects used as the semantic bridge between parsing and exporting.
- This separation keeps the exporter from depending directly on AST details and facilitates future output generation.
- Interactions and operands store fragments in execution order. An operation's top-level interaction owns its execution lifeline. Nested blocks, combined fragments, and operands share that lifeline through coverage. The sequence exporter walks those fragments in order.

### Export stage

- `PlantUMLExporter` and related helpers project the intermediate model into PlantUML text.
- Different command-line modes select different slices of the model to render.
- Class and inheritance views classify a type using its inherited operations. The structural fixtures show qualified enum types, symbolic array bounds such as `[Extent + 1]`, and unbounded multiplicities such as `[0..*]`. [Enum fixture](../tests/expected/enum_fixture.txt) · [Class fixture](../tests/expected/class_fixture.txt)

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

## Configuration and analysis ownership

`UMLConfig` owns one `Settings` value containing both analysis and export options.
Defaults live beside the fields in `inc/UMLConfig.h`; getters, setters, option
names, and local-directive precedence remain the public interface. Only immutable
lookup tables are static. Add future options to `Settings` and the existing
accessor/CLI policy: ordinary memberwise settings copying includes them without
an additional copy list or an application-specific schema.

Each configuration also holds an explicit shared `UMLAnalysisContext`. It owns
source locations keyed by semantic objects, local directive flags, and comment
text caches. `recordLocation`, `getLocation`, `extractLocalFlags`, and
`getLocalFlags` delegate to this context. Reads do not insert missing entries;
`getLocalFlags` now returns a const reference. Locations intentionally retain
semantic objects until the context's last owner releases it. This is separate
from the metamodel's own relationships and ownership.

Default construction creates independent settings and a fresh context. Copy
construction and copy assignment copy **settings only**, creating fresh, empty
metadata (self-assignment is a no-op). To reuse a parsed model with different
export settings, explicitly bind those settings to that model's context:

```cpp
UMLConfig defaults;
UMLConfig analysisConfig(defaults); // independent settings, empty metadata
TreeParserVisitor visitor(analysisConfig);
TreeParserActionFactory factory(visitor);
tool.run(&factory);
visitor.resolveGeneralizations();
visitor.completeVirtualCalls();

UMLConfig exportSettings(analysisConfig); // settings only
exportSettings.setScale("0.75");
UMLConfig boundExport(exportSettings, analysisConfig.analysisContext());
PlantUMLExporter exporter(boundExport, visitor.getNamespaces(), visitor.getClasses());
exporter.writeUML();
```

The visitor borrows its configuration; keep that configuration alive and do not
replace its context while parsing. The factory and its actions borrow the visitor.
Use a new visitor and a fresh context for a new analysis, and reuse one visitor
across the translation units belonging to that analysis. No global visitor
registration is needed. Comment helpers and the source-location overload of
`appendFunctionCall` take an explicit configuration. Naming helpers that require
fallback record ordinals take the visitor's `LocalRecordOrdinalState` explicitly.

At `EndSourceFileAction`, the visitor clears declaration-pointer indexes, fallback
record ordinals, Clang file IDs, ignored-macro caches, and raw/cleaned comment
caches, and drops AST/preprocessor/diagnostic pointers. Manual AST users must call
`endTranslationUnit()` before destroying their AST. Qualified-name, operation
signature, namespace, class, and dummy endpoint indexes contain semantic data
and remain available across translation units. Qualified names and aliases are
computed from the model; class-classification memoization is local to a single
recursive query, so neither helper retains a process-wide model cache.

Virtual dispatch resolution gathers Clang's final-overrider information while each
translation unit's AST is live. After all translation units have been analyzed and
generalizations resolved, `completeVirtualCalls()` uses the saved semantic identities
and UML objects to populate the reserved `alt` fragments. Call it before exporting
so the exporter receives a complete model.

`PlantUMLExporter` owns an immutable settings snapshot and shares the explicitly
supplied analysis context. Its letters borrow that stable snapshot. It can outlive
the caller's configuration and visitor; it is intentionally non-copyable and
non-movable. Destroying it releases its context and model references. Export
settings changes require a new exporter. `openDiagram(config)` computes each
header from that export's scale and returns a string by value.

These foundations support sequential independent analyses and exports. They do
not introduce a persistent session, incremental reparsing, or a guarantee that
shared mutable models/contexts can be used concurrently. LLVM's CLI option
registry remains confined to the executable; library callers configure
`UMLConfig` directly.

## Retained expression notation

Expression extraction retains both complete unqualified and receiver-qualified
notations in an application `OpaqueExpression` subclass. Only PlantUML export
helpers read `qualify-expr-callees`; switching that setting requires a new exporter,
not another Clang analysis. Bit-field widths belong to the attribute rather than
its type name. Template expression actuals retain notation through type/signature
rendering and export aliases. See [the implementation contract](expression-qualification.md)
for APIs, fallback rules, compatibility details, migration coverage, and validation.
