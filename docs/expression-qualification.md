# Retained expression qualification — REF-001

## Component contract

`TreeParser` composes two complete expression spellings in one textual AST
traversal, independently of the analysis configuration. Retained expressions
contain owned strings, no Clang pointers, configuration references, exporter
references, or evaluated behavior. They remain usable after translation-unit,
visitor, and source-buffer teardown.

Only the exporter subsystem reads `UMLConfig::isQualifyExprCallees()`. Its single
rendering read is in `PlantUMLHelpers::expressionLanguage`; the CLI still populates
the existing setting and `UMLConfig::Settings` remains its sole definition.
The option defaults to the unqualified form.

Exporters keep the existing immutable settings snapshot and explicitly shared
analysis-context contract. To switch qualification, construct another exporter
against the retained model and context. Export does not change the model.

## Application API and storage

`inc/ExpressionNotation.h` defines `ExpressionNotation`, an application subclass of
`UML::Values::OpaqueExpression`. Its inherited `body` and `language` arrays are the
only retained expression-text payload, paired by position. Identifiers are:

| Constant | Stable language identifier | Meaning |
| --- | --- | --- |
| `Unqualified` | `cppuml.expr.unqualified` | Existing qualification-off notation |
| `ReceiverQualified` | `cppuml.expr.receiver-qualified` | Existing qualification-on notation |

These identify cppuml expression notations, not evaluated UML String values.
`stringValue()` returns the unqualified form by application convention; generic
metamodel evaluation is unchanged. Behavior and derived result are absent.

Supported notation mutation and access:

- `setForm(identifier, text)` inserts a form or replaces that identifier's body.
  Empty identifiers throw `std::invalid_argument`. Updates preserve array pairing
  even if allocation fails. Equal bodies under different identifiers remain
  separate entries.
- `findForm(identifier)` returns a pointer to the exact body, or null for a
  missing/unknown identifier. A present empty string is a valid body.
- `selectForm(identifier)` returns the requested form, otherwise unqualified,
  otherwise an empty string. It never selects an arbitrary unknown language.
- `removeForm(identifier)` removes the paired entry; missing identifiers are a
  no-op. `clearForms()` clears both arrays.
- Inherited independent `add/remove/clearBody` and `add/remove/clearLanguage`
  virtual calls throw `std::logic_error`, including through a base pointer.
  Explicitly invoking base-class implementations or modifying protected storage
  in another subclass is outside the supported mutation contract.

References/pointers returned by form accessors must not be retained across
mutation. The existing metamodel behavior setters are not part of the application
notation mutation API; application producers leave behavior/result absent.

`ExpressionText` is the temporary paired-stream builder. Ordinary tokens append to
both streams; appending another builder composes corresponding forms.
`appendReceiver(name)` adds a known receiver and `::` only to the qualified
stream. `retain()` produces an owning `ExpressionNotation`; temporary streams do
not survive extraction. There is deliberately no implicit single-string conversion.

`ExpressionType` and `ExpressionComment` require a non-null shared notation and
expose `getExpression()`. Their compatibility `getName()`/`getBody()` accessors
refer directly to the unqualified body; they do not duplicate expression payloads.

## Producer and consumer migration

| Producer | Retained owner | Export consumer |
| --- | --- | --- |
| Statement conditions and case expressions | Existing operand → guard → specification | Sequence guard rendering through `expressionText` |
| Negated alternatives, coroutine/coreturn labels, block labels | Same singular specification association | Sequence block rendering |
| In-class initializers | Existing property `defaultValue` | Class attribute rendering |
| Parameter defaults | Existing parameter `defaultValue` | `buildOperationSignature(config, ...)` |
| Bit-field widths | `AttributeImpl::setBitWidth` / `getBitWidth` | `rebuildAttributeTypeString(config, ...)` in Class and generalization letters |
| Expression-valued template arguments | `ExpressionType` as the substitution's owned actual | Recursive `rebuildTypeString`, binding strings, and `exportAlias` |
| Indirect-goto expression annotations | `ExpressionComment` in the existing comment association | `commentText` where existing Sequence annotation policy permits emission |

`ParameterImpl::getDefaultKW()` derives its compatibility string from an enriched
default. Its public legacy `setDefaultKW(text)` clears the expression association
before setting a plain default. Parser code uses `setDefaultValue()` directly.
The exporter continues to support ordinary `ValueSpecification` defaults and
plain inherited default strings.

Plain textual values use `LiteralStringImpl`, derived from the metamodel's
`LiteralString`. It uses inherited `_value` storage and overrides `stringValue()`
and numeric/boolean conversions to preserve application behavior. Multiplicity
text (including symbolic bounds and `*`) and fixed guard labels therefore keep
their existing exporter behavior without metamodel or exporter changes.

Numeric values use `LiteralIntegerImpl`, derived from the metamodel's
`LiteralInteger`. It uses inherited `_value` storage and overrides `stringValue()`
and numeric/boolean conversions to preserve application behavior for numeric values.

Existing type objects and nested template bindings remain associated with their
owners. Neither intermediate default fields nor expression actual names select a
configuration-dependent string during extraction. `getTemplateBindingString`,
`rebuildTypeString`, and `buildOperationSignature` now take an explicit export
configuration. `exportAlias(config, element)` recursively follows substitutions
so template-expression spellings also preserve legacy PlantUML aliases. Semantic
identity helpers remain configuration-independent.

### Bit-field compatibility

Previously `TreeParserClass` appended `" : " + width` to the field type's name.
That flattened the selected expression and could rename a shared type. The width
now belongs to the attribute; ordinary attributes have no width association.

Export builds a temporary display type using the selected width, then applies
the existing type-name sanitizer and relationship formatting. The temporary
object is never attached to the retained model. This deliberately preserves
legacy underscores and bit-field association text as well as visible width
notation. Correcting those formatter artifacts is separate work.

### Receiver formatting and partial models

The previous qualification branch called `buildType` with a temporary class.
That call could materialize class records, instantiate template bindings,
register dependencies, suppress export records, and attach location metadata.
Simply making it unconditional would introduce side effects when qualification
was off.

`TreeParserType::describeReceiverType` instead reads known Clang receiver type
facts during extraction. It handles aliases, parenthesized/elaborated types,
template declarations and record identities without invoking model-building
operations. It preserves existing receiver-template spelling rather than adding
new template detail. Unknown receiver facts add no invented prefix. An absent
method declaration keeps the existing unnamed-function fallback rather than
dereferencing null.

For `a.member(b)` with receiver type `Number`, the retained forms are `member(b)`
and `Number::member(b)`. Operator calls keep their operator syntax, such as
`a + b`, `a++`, and `a[b, b]`. A nested member call can still be qualified inside
an operator operand, as in `a[Number::member(b)]`. These cases are covered by the
November call-expression formatting regression. [Formatting cases](../tests/call_expression_formatting.cpp)

## Validation

Run the current suite with `ctest --test-dir build-macos --output-on-failure`
or use `build-linux` for the Linux preset. The current suite includes the
call-expression formatting regression as well as the original model and CLI
expression tests. [CTest registration](../CMakeLists.txt)

### October 2026 validation record

Baseline: parent `44cd2b2` on `refactor/StringExpressions`. The pre-change native
binary was preserved before source migration. Four new golden files were
generated with that binary, including the later-added dependent template and
alias cases. Existing expected fixtures were not changed.

macOS arm64, LLVM/Clang 21.1.8:

```sh
cmake --preset macos
cmake --build --preset macos --parallel 6
ctest --test-dir build-macos --output-on-failure
```

All five tests passed:

- `expression_cli_regression`: Class and Sequence output for both flag values
  against pre-change golden files; output-I/O diagnostic/exit contract; a source
  audit rejecting qualification-setting access in TreeParser.
- `expression_qualification`: paired mutation, identical forms, strict lookup,
  missing/unknown/empty fallback, temporary-string lifetime, ordinary values,
  legacy defaults and generated annotations. Both analysis settings retain both
  forms; after Clang/visitor teardown, independent exporter snapshots export
  off/on/off without source files. A reachable-model snapshot checks unchanged
  names, associations, defaults, widths and notation payloads. Partial sources
  still report errors while retaining a usable model.
- `configuration_ownership`: existing settings/context/lifetime checks, extended
  to check qualification default isolation and settings-copy behavior.
- `interaction_ownership`: existing calls, endpoints and fragment ownership.
- `cppuml_fixture_regression`: all existing fixture output.

An additional pre-change/current comparison for template receivers occurring only
in initializers, defaults and widths (including an alias) matched for both flag
values. `otool -L build-macos/cppuml` lists LLVM and system libraries, with no Qt.
`git diff --check` passes. The pre-existing LLVM comment-header deprecation warning
remains; there are no new compiler diagnostics.

The user confirmed that Linux tests passed on October 17, 2026, using:

```sh
cmake --preset linux
cmake --build --preset linux
ctest --test-dir build-linux --output-on-failure
```

After the user's subsequent formatting edits, the macOS build and all five tests
were rerun successfully, including both diagram regression suites. The Linux
result above is user-reported; it was not rerun on this macOS host.

## Focused documentation diagram

Generated after the macOS tests passed, using application sources and only
application classes as explicit selections:

```sh
build-macos/cppuml -p build-macos --diagram=class \
  --classes=ExpressionNotation,ExpressionText,ExpressionType,ExpressionComment,AttributeImpl,ParameterImpl \
  --skip-std-objects --hide-dependencies --operation-parameters --operation-names \
  --output=docs/diagrams/expression-qualification.puml \
  src/PlantUMLHelpers.cpp
```

See [the generated PlantUML source](diagrams/expression-qualification.puml).
Metamodel ancestors may appear through relationships; no metamodel class was
explicitly selected and no metamodel source was changed.

## Later interactive integration

Retain the analysis's namespaces/classes and its `UMLAnalysisContext`. For a new
selection, copy settings with `UMLConfig(exportSettings, retainedContext)`, set
`setQualifyExprCallees(...)`, and construct a new `PlantUMLExporter` against that
same model. Use named-form accessors for an expression preview; do not modify
expressions to change a view. Consumers of the changed export helpers must pass
their export configuration explicitly.

Synchronization of interactive controls and persistence belongs to the interactive
application. The retained forms are display strings for a parsed model.
