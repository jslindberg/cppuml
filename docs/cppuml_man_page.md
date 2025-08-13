%COMMAND(1) USER COMMANDS
# NAME

**command** — Generate UML-style diagrams from annotated C++ source files using Clang

# SYNOPSIS

**command** [*non-positional-options*] <*filenames*> -- <*clang-options*>

# DESCRIPTION

**command** analyzes C++ source files to generate diagrams or metadata based on provided arguments and embedded annotations.  
It supports two categories of non-positional options:

1. **Option lists**, passed as `--<name>=<option1,option2,...>`
2. **Boolean flags**, passed as standalone `--<name>`

The filenames must all point to valid C++ source files (`.cpp`, `.cxx`, `.cc`, etc.). The double-dash (`--`) delimits command options from arguments intended to be passed directly to the Clang frontend.

# NON-POSITIONAL ARGUMENTS

## Option List Parameters

The following arguments require a comma-separated list of sub-options:

- `--diagram=<class|sequence|ancestor|descendant|parentchild>`
   - Specify the type of diagram to draw as one of the following.
      - `class`: Draw a UML Class Diagram containing the requested classes and all of their associated classes including generalizations and dependencies.
      - `sequence`:  Draw a UML Sequence Diagram containing the requested functions on the requested classes and all of their called functions.
      - `ancestor`:  Draw a UML Class Diagram containing the requested classes and all of their ancestor classes.  Only generalization relationships are shown.
      - `descendant`:  Draw a UML Class Diagram containing the requested classes and all of their descendant classes.  Only generalization relationships are shown.
      - `parentchild`:  Draw a UML Class Diagram containing the requested classes and all of their ancestor and descendant classes.  Only generalization relationships are shown.
- `--class=<class::name::one[,class::name::two]>`
   - Include all of the named classes in the requested diagram.  The requested classes will be drawn if they appear in the provided source files along with any related classes as necessary for the requested diagram type.  Any number of classes may be specified.  Class names must be fully qualified.
- `--function=<myFunc1[,myFunc2]>`
   - Include all of the named functions as found function calls in the requested sequence diagram.  Any number of functions may be specified.
- `--xclass=<class::name::one[,class::name::two]>`
   - Future feature
- `--xfunction=<myFunc1[,myFunc2]>`
   - Future feature
- `--generalization-visibility=<none|nonpublic|all>`
   - One of the following options may be used to draw visibility stereotypes on generalization relationships.  If the argument is not specified, `nonpublic` will be used.
      - `none`:  No visibility stereotypes will be drawn on generalization relationships.
      - `nonpublic`:  Only private and protected generalization stereotypes will be drawn.
      - `all`:  All generalization visibility stereotypes will be drawn.
- `--utility-pseudoclass=<name>`
   - Since UML does not include notation for diagramming non-class functions, any such functions that need to be drawn will be shown as a member of a utility class.  This option specifies the name to use for the utility class.  The default name for this class is `UtilityFunctions`.
- `--operator-pseudoclass=<name>`
   - Since UML does not include notation for diagramming non-class functions, any such operator functions that need to be drawn will be shown as a member of a utility class.  This option specifies the name to use for the utility class.  The default name for this class is `OperatorFunctions`.
- `--scale-diagram=<###>`
   - PlantUML diagram images have a maximum size, but the diagram may be scaled to fit into that maximum.  The option given to this argument will be written directly to the output file as the document scale factor.  The valid range of values is greater than zero and less than or equal to one.  Values outside of this range will be ignored.
- `--comment-flag=<marker>`
   - Options to the diagram may be specified by adding annotations in the header comments of classes as shown in the example below in the **EMBEDDED SOURCE ANNOTATIONS** section.  The options are indicated in the comments by a marker string that defaults to `<>->`.  Use this option to select an alternate marker string for embedded annotations.
- `--no-draw-function`
   - Function names following this argument will not be drawn in the sequence diagram.  The names used in this argument are the initial components of a fully-qualified name.  Any function whose beginning name components entirely match the specified name will not be drawn.  Specifying the fully-qualified name of a class or namespace will cause all functions in that namespace to not be drawn.  `--function` supercedes this function.
- `--no-descend-function`
   - Function names following this argument will be drawn in the sequence diagram, but no function calls within that function will be drawn.  The names used in this argument are the initial components of a fully-qualified name.  Any function whose beginning name components entirely match the specified name will not be drawn.  Specifying the fully-qualified name of a class or namespace will cause all functions in that namespace to not be drawn.
-  --ignore-macro
   - Statements contained in macros named following this argument will be ignored in sequence diagrams.  A match is made if the supplied name appears anywhere in the macro name.  It does not have to be an exact match.

These must be specified in the format:

```
--diagram=class
--class=package::ClassOne,package::ClassTwo,package::ClassThree
```

## Boolean Flags

The following flags are passed as simple switches. Their presence alone enables the respective behavior:

- `--elide-instructions`
   - When this argument is present the annotations described below will be stripped from comments in the diagrams.  Otherwise comments will be drawn verbatim from the source.
- `--simple-types`
   - When specified only the names of types are drawn for attributes in a class.
- `--complex-types`
   - When specified all details of the type, visibility, array size, etc., are drawn for attributes in a class.  This is the default behavior.
- `--draw-packages`
   - Draw UML package elements around classes.  Classes will be drawn with their simple names.  This is the default behavior.
- `--draw-fully-qualified-names`
   - Do not draw UML package elements.  Classes will be drawn with fully qualified names.
- `--draw-comments`
   - When specified comments will be drawn in the diagram.  The default is to draw no comments.
- `--include-location-comments`
   - When comment drawing is enabled draw automatically generated comments for the location of the attached definition.
- `--include-call-location-comments`
   - When comment drawing is enabled draw automatically generated comments for the location of function calls in sequence diagrams.
- `--include-block-location-comments`
   - When comment drawing is enabled draw automatically generated comments for the location of the start of loops and other blocks.
- `--include-typedef-comments`
   - When comment drawing is enabled draw automatically generated comments for the typedefs of the attached definition.
- `--canonicalize-locations`
   - When drawing location comments canonicalize the full path names of the files.
- `--file-only-locations`
   - When drawing location comments use only the file name without any path.
- `--omit-location-line`
   - When drawing location comments omit the line and column numbers and draw only the file name.
- `--qualify-expr-callees`
   - When this flag is specified messages in sequence diagrams will be drawn with the fully qualified name of the function call and its parameters.  Otherwise only the function name will be drawn.
- `--simple-sequence-objects`
   - When this flag is specified only the name of the class will be drawn at the top of the lifeline in sequence diagrams.  When not present the fully-qualified name will be drawn.
- `--sequence-object-templates`
   - When this flag is epecified template parameters are drawn on the object lifelines.
- `--enable-autonumber`
   - This flag turns on the autonumber feature of PlantUML for sequence diagrams.
- `--hide-dependencies`
   - When this flag is specified only associations and generalizations will be drawn on class diagrams.
- `--operation-templates`
   - When this flag is specified template arguments will drawn on operation signatures.
- `--operation-parameters`
   - When this flag is specified parameters will be drawn with operation signatures.
- `--operation-names`
   - When this flag is specified parameter names will be drawn along with the types in operatin signatures.  This flag has no effect unless operation-parameters is also specified.
- `--operation-qualify-parameters`
   - When this flag is epecified parameter types will be drawn with their fully-qualified names.  This flag has no effect unless operation-parameters is also specified.
- `--skip-std-objects`
   - When this flag is specified operation calls on classes in the C++ standard library will not be drawn in sequence diagrams.  This argument is a shorthand representation of `--no-draw-function=std`.

# EMBEDDED SOURCE ANNOTATIONS

Class declarations in C++ source files may contain annotations in the form of specially formatted header comments. These influence diagram generation at a finer granularity and override or supplement command-line options.  One option appears on each line following the signaling string '<>->'.

Example:
```cpp
// <>->draw class
// <>->public only
// <>->draw location comments
class MyComponent {
  ...
};
```

### Recognized comment-based directives:

- `draw class`
- `public only`
- `simple types`
- `complex types`
- `draw packages`
- `draw fully qualified names`
- `draw comments`
- `draw location comments`
- `draw call location comments`
- `draw block location comments`
- `draw typedef comments`
- `draw function`
- `generalization visibility none`
- `generalization visibility nonpublic`
- `generalization visibility all`
- `draw operation templates`
- `draw operation parameters`
- `draw operation names`
- `draw operation parameters qualified`

# EXAMPLES

```sh
command --diagram=class,function --generalization-visibility=all --draw-comments example.cpp -- -std=c++17 -Iinclude/
```

```sh
command --skip-std-objects --operation-names file1.cpp file2.cpp -- -Wall
```

# SEE ALSO

- `clang(1)`
- `doxygen(1)`
- `graphviz(1)`

# AUTHOR

Developed by the [Your Team/Organization]. Contributions welcome.

# BUGS

Report issues at: https://gitlab.com/your-repo/issues
