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

The filenames must all refer to valid C++ source files (`.cpp`, `.cxx`, `.cc`, etc.).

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
- `--output=<filename>`
   - File to which diagrams specified by --diagram should be written.
- `--class=<class::name::one[,class::name::two]>`
   - Include all of the named classes in the requested diagram.  The requested classes will be drawn if they appear in the provided source files along with any related classes as necessary for the requested diagram type.  Any number of classes may be specified.  Class names must be fully qualified.
- `--function=<myFunc1[,myFunc2]>`
   - Include all of the named functions as found function calls in the requested sequence diagram.  Any number of functions may be specified.
- `--xclass=<class::name::one[,class::name::two]>`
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
-  `--ignore-macro`
   - Statements contained in macros named following this argument will be ignored in sequence diagrams.  A match is made if the supplied name appears anywhere in the macro name.  It does not have to be an exact match.
-  `--no-operation-block`
   - Do not draw the operation block for any of the listed classes.
-  `--no-attribute-block`
   - Do not draw the attribute block for any of the listed classes.
- `--max-descent`
   - Descend only the given number of call levels inside any found functions on a sequence diagram.  When unspecified until no further function calls are found or recursion is detected.

Example diagram and class arguments:

```
--diagram=class
--class=package::ClassOne,package::ClassTwo,package::ClassThree
```

## Boolean Flags

- `--elide-instructions`
   - When this argument is present the annotations described below will be stripped from comments in the diagrams.  Otherwise comments will be drawn verbatim from the source.
- `--simple-types`
   - When specified, only the names of types are drawn for attributes in a class.
- `--complex-types`
   - When specified, all details of the type, visibility, array size, etc., are drawn for attributes in a class.  This is the default behavior.
- `--draw-packages`
   - Draw UML package elements around classes.  Classes will be drawn with their simple names.  This is the default behavior.
- `--draw-fully-qualified-names`
   - Do not draw UML package elements.  Classes will be drawn with fully qualified names.
- `--draw-comments`
   - When specified, comments will be drawn in the diagram.  The default is to draw no comments.
- `--include-location-comments`
   - When comment drawing is enabled, draw automatically generated comments for the location of the attached definition.
- `--include-call-location-comments`
   - When comment drawing is enabled, draw automatically generated comments for the location of function calls in sequence diagrams.
- `--include-block-location-comments`
   - When comment drawing is enabled, draw automatically generated comments for the location of the start of loops and other blocks.
- `--include-typedef-comments`
   - When comment drawing is enabled, draw automatically generated comments for the typedefs of each class in a class diagram.  The comment will list all typedefs based on the class that are found in the parsed code.
- `--canonicalize-locations`
   - When drawing location comments, canonicalize the full path names of the files.
- `--file-only-locations`
   - When drawing location comments, use only the file name without any path.
- `--omit-location-line`
   - When drawing location comments, omit the line and column numbers and draw only the file name.
- `--qualify-expr-callees`
   - When this flag is specified, messages in sequence diagrams will be drawn with the fully qualified name of the function call and its parameters.  Otherwise only the function name will be drawn.
- `--simple-sequence-objects`
   - When this flag is specified, only the name of the class will be drawn at the top of the lifeline in sequence diagrams.  When not present the fully-qualified name will be drawn.
- `--sequence-object-templates`
   - When this flag is epecified, template parameters are drawn on the object lifelines.
- `--enable-autonumber`
   - This flag turns on the autonumber feature of PlantUML for sequence diagrams.
- `--hide-dependencies`
   - When this flag is specified, only associations and generalizations will be drawn on class diagrams.
- `--operation-templates`
   - When this flag is specified, template arguments will drawn on operation signatures.
- `--operation-parameters`
   - When this flag is specified, parameters will be drawn with operation signatures.
- `--operation-names`
   - When this flag is specified, parameter names will be drawn along with the types in operation signatures.  This flag has no effect unless operation-parameters is also specified.
- `--operation-qualify-parameters`
   - When this flag is epecified, parameter types will be drawn with their fully-qualified names.  This flag has no effect unless operation-parameters is also specified.
- `--skip-std-objects`
   - When this flag is specified, operation calls on classes in the C++ standard library will not be drawn in sequence diagrams.  This argument is a shorthand representation of `--no-draw-function=std`.  When applied to class diagrams it causes dependencies to classes in the standard library to not be drawn.  Stronger associations will still be drawn.
- `--no-draw-create`
   - When this flag is specified, sequence diagrams will not emit PlantUML `create` or `destroy` directives.  Constructor and destructor messages will still be drawn as normal messages.  This option is intended as a workaround for PlantUML rendering problems involving participant creation and destruction.
- `--draw-std`
   - Draw classes from the std namespace on class diagrams.  Default is to not draw these classes.
- `--draw-gnu-cxx`
   - Draw classes from the __gnu_cxx namespace on class diagrams.  Default is to not draw these classes.
-  `--public-only`
   - Only draw public functions in class diagrams or use public functions as found functions in sequence diagrams.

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

The directives below apply only the the class or function defined below the comment.  Directives not found in a class or function header comment are ignored.
- `draw class`
   - Draw the class defined adjacent to this header comment.
- `public only`
   - Only draw the public functions of the class or use the public functions as found functions in sequence diagrams.
- `simple types`
   - Draw only simple type names for the attributes of the class.  This directive overrides the `--complex-types` command line argument for this class.
- `complex types`
   - Draw complex types names for the attributes of the class.  This directive overrides the `--simple-types` command line argument for this class.
- `draw packages`
   - Draw packages for the class.  This directive overrides the default behavior of fully-qualified names for this class.
- `draw fully qualified names`
   - Draw fully qualified names for this class.  This directive overrides the `--draw-packages` command-line argument.
- `draw comments`
   - Draw comments for this class.
- `draw location comments`
   - Draw location comments for this class if `draw comments` or `--draw-comments` is specified.
- `draw call location comments`
   - Draw call location comments for this class if `draw comments` or `--draw-comments` is specified.
- `draw block location comments`
   - Draw block location comments for this class if `draw comments` or `--draw-comments` is specified.
- `draw typedef comments`
   - Draw typedef comments for this class if `draw comments` or `--draw-comments` is specified.
- `draw function`
   - Include the function in class diagrams and as a found function in sequence diagrams.
- `generalization visibility none`
   - No visibility stereotypes will be drawn on generalization relationships of this class.
- `generalization visibility nonpublic`
   - Only private and protected generalization stereotypes will be drawn on generalization relationships of this class.
- `generalization visibility all`
   - All generalization visibility stereotypes will be drawn on generalization relationships of this class.
- `draw operation templates`
   - Draw the template parameters of this operation.
- `draw operation parameters`
   - Draw the types of the parameters of this operation.
- `draw operation names`
   - Draw the names of the parameters of this operation if the types are also drawn.
- `draw operation parameters qualified`
   - If the types of the parameters are drawn, use fully-qualified names.
-  `no operation block`
   - Do not draw the operation block for any of the listed classes.
-  `no attribute block`
   - Do not draw the attribute block for any of the listed classes.

# EXAMPLES

```sh
command --diagram=class,sequence --class=MyClass --generalization-visibility=all --draw-comments example.cpp -- -std=c++17 -Iinclude/
```
Draw both class and sequence diagrams for the class MyClass in the global namespace.  Include all functions defined in MyClass in the sequence diagram and all of their visible called functions, and show all dependencies of MyClass.  Show all visibility stereotypes on generalization arrows in the class diagram.  Draw only user comments in both diagrams.  Examine the file example.cpp and its headers.

```sh
command --diagram=class --class=MyClass --skip-std-objects --operation-parameters --operation-names file1.cpp file2.cpp -- -Wall
```
Draw draw a class diagram for the class MyClass in the global namespace.  Include all dependencies on MyClass except for the standard library.  Draw the full parameter signature of each classes' member functions.

# SEE ALSO

- `clang(1)`

# AUTHOR

Developed by the [Your Team/Organization]. Contributions welcome.

# BUGS

Report issues at: https://gitlab.com/your-repo/issues
