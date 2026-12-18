# End-to-End Architecture

## Overview

In this tutorial I will describe the architecture of `cppuml`.
I will first cover the physical structure of the application and its foundational pipes-and-filters architecture pattern.
Within that architecture I will then describe the data flow through the stages from code to PlantUML.
Then I will briefly introduce two topics that will be covered in more detail in the next two tutorials, integration with the Clang tools library and the patterns for constructing the UML model and translating it to PlantUML.
The main program files that I will discuss are [**src/main.cpp**](/Users/jsl/Projects/cppuml/cppuml/src/main.cpp), [**inc/TreeParser.h**](/Users/jsl/Projects/cppuml/cppuml/inc/TreeParser.h), and [**inc/UMLExporter.h**](/Users/jsl/Projects/cppuml/cppuml/inc/UMLExporter.h).

### Prerequisites

The discussion in this tutorial assumes a basic knowledge of these topics:
- Software development in C++
- Knowledge of object oriented software patterns

### What You Will Learn

- I will first describe the allocation of functionality to the stages of the pipe-and-filters architecture.
- Next will be the flow of data through those stages.
- Then i will cover the integration of the Clang tools library for AST generation.
- Next I will describe the basic process for transforming the AST into the UML model.
- Finally I will introduce the mechanism for the final transformation from the UML model to UML diagrams in PlantUML.

Several of these topics will be elaborated in more detail in subsequent tutorials.

---

# Problem Statement

To get from C++ source code to PlantUML diagrams the source code must go through three transformations, from the text of the source code to the semantically meaningful representation of the AST, extraction from the AST of the software abstractions expressed by UML, and assemblage of the UML abstractions needed for each requested diagram.  Following the principle of separation of concerns, each of these transformations should be kept distinct from the others.  Further, the first transformation is a uniquely complex problem that has already been solved by the Clang tools, and should not be reimplemented.  Finally, the last transformation should be implemented in a way that allows it to be augmented with new diagram types or replaced entirely with other diagram output formats, e.g., Mermaid.

---

# Architecture

## Pipes-and-Filters

The problem described above is a classic example of a data flow transformation solved by the architecture style of the same name, also known as the pipes-and-filters architecture.  This architecture style is authoritatively described by [Buschmann96] as an architectural pattern.  The single pipeline of this implementation of the architectural style is illustrated in Figure 1.  An upcoming tutorial will have more to say about the pipes-and-filters-ness of this application.

`--C++-->` **Clang** `--AST-->` **TreeParserVisitor** `--UML-->` **UMLExporter** `--PlantUML-->` **_PlantUML_**

**Figure 1**

The input data to the pipeline is, of course, C++ source code. [`Note 1`]
The first stage of the pipeline receiving that source code is the Clang tools library, the details of which are described below.
This stage is implemented entirely by the Clang library apart from some light orchestration performed by the `cppuml` application.
The output data from the first stage is an AST for each translation unit provided to Clang.
The AST is input to the second stage, `TreeParserVisitor`.
This class is derived from the base class provided by Clang tools to support extraction of the AST and to allow a client application like `cppuml` to easily find just the parts of the AST that it is interested in.
`TreeParserVisitor` is accompanied by a large collection of support functions for interpreting the AST content into UML.
The UML model is the output data of the second stage, and input to the final stage, `UMLExporter`.
That class is the component interface to a collection of diagram exporting classes, one for each type of diagram that `cppuml` can produce.
The data output from that stage is one or more PlantUML diagram description files.
**Figure 1** shows a notional fourth pipeline stage, which is the `PlantUML application itself, but that is one of any number of PlantUML generators outside of the scope of the `cppuml` application.

### Component Stages

**Figure 2** illustrates the classes that make up each of the three stages.  None of these stages directly interacts with the others except for the data structure that is shared between each pair of stages.  Here I will introduce the major classes making up each stage and that stages internal structure.

![Figure 2 Top-level structure](figures/0-Introduction/0.0-Architecture.png)**Figure 2** [`Note 2`]

#### Clang

While they are orchestrated by the `cppuml` main program in **src/main.cpp**, the first stage is composed primarily of classes from the Clang libraries and the underlying LLVM libraries.
The main program establishes the configuration and the files to be parsed, and turns control over to Clang.
Clang consumes the files and produces the AST, the data type metaphorically passed through the pipe to the next stage of the architecture.
The main function's initialization also creates the TreeParserVisitor of the second stage and assigns it the Clang.
Clang itself then handles the transfer of the AST to the visitor as the second stage of the pipeline.
The specific classes that participate in this stage are described in _Clang Classes Used_ section below.

#### TreeParserVisitor

Once ClangTool receives control it performs a variety of clang tooling actions which are hidden from us, except for the TreeParserAction defined by cppuml.
Of course, these include actions to run enough of the C++ compiler to generate the AST.
It performs this action separately on each translation unit, and then using the previously initialized TreeParserConsumer invokes TreeParserVisitor on it.
This action delegates control temporarily to `cppuml` code for the second stage with the effect that control ping-pongs between Clang and TreeParserVisitor until all of the source files have been processed.
TreeParserVisitor uses mostly the clang::Decl subtypes NamespaceDecl, CXXRecordDecl, and FunctionDecl as starting points to extract the namespaces, classes and structs, and functions and methods.
The same TreeParserVisitor instance is used for all of the source files.
It is supported by a collection of helper functions responsible for the details of the various UML elements:  classes, comments, operations, statements, templates and types, but the main control flow remains in TreeParserVisitor.
Once ClangTool is finished, it returns control to the main program, which calls the resolveGeneralizations cleanup method on TreeParserVisitor.
At this point TreeParserVisitor contains a complete UML model of the code.

#### UMLExporter
Now back in the main program, cppuml creates an instance of PlantUMLExporter to create the diagrams defined by the program configuration.
The entire UML model from across all of the parsed code is extracted from TreeParserVisitor as a list of UML Namespaces and another of Classes.
PlantUMLExporter's constructor stores the model and decides from the configuration which diagrams to create.
More than just drawing diagrams, PlantUMLExporter and its supporting classes do the work of extracting from the comprehensive UML model just the relevant information required for each diagram.
It is PlantUMLExporter that finds just the generalization relationships about classes to draw an ancestor diagram or the method bodies to draw a sequence diagram.
This is important to the program architecture because it separates UML model generation in TreeParserVisitor from diagram generation here.
Then the main function calls PlantUMLExporter::writeUML to actually draw the diagrams, and that is the end.

# Component Detail

## Integration with Clang Tools

### Clang Classes Used

The expanded view of the classes in this stage in **Figure 3** shows the three LLVM classes that are used directly, InitLLVM and llvm::Expected and llvm:\:cl:\:OptionCategory, surrounded by their numerous support classes.  
InitLLVM is the first class that an application creates for use of the LLVM.
It uses the program's command line arguments to initialize the LLVM libraries and also sets up signal handlers to catch faults in the application code, i.e., `cppuml`, that Clang calls into during the second stage.
InitLLVM is an RAII class, and therefore instantiated as an automatic variable, which then cleans up after itself at the end of main.
Expected<> is a container class for its template argument implemented as a tagged union.  It holds either an instance of the template argument, or an error.
In practice its behavior is similar to std::optional, and here it is used to hold the parsed command line options for the program.
If any unknown options are encountered on the command line main will detect that error by checking the status of Expected<>, report the error and terminate.

![Figure 3 LLVM Stage structure](figures/1-Architecture/1.1-Architecture-Stage1.png)**Figure 3** [`Note 3`]

`cppuml` uses LLVM's built-in command line processing features from the llvm::cl package, whose initialization occupies the first half of **src/main.cpp**.
The OptionCategory is created to mark all of the command line options, specified by the llvm:\:cl:\:list<> objects, as belonging to `cppuml` for purpose of error reporting.
The llvm:\:cl:\:list<> object allows specifying the semantics, default values and description of each command line argument.

The CommonOptionsParser object stored in the Expected<> is the program's first direct interaction with the Clang libraries through the contents of the clang::tooling package, the Clang library's API for accessing and controlling the tool libraries.
CommonOptionsParser handles initialization of the command line arguments contained in the llvm:\:cl:\:list objects along with the help output print when a command parsing error is detected.
The preceding call to HideUnrelatedOptions forces that only the options identified with the OptionCategory will appear in the help, focusing the output on `cppuml`.
Then it fills the values of the list objects that the processCPPUMLArguments method uses to initialize the UMLConfig object.

The final action of CommonOptionsParser relevant to `cppuml` is to produce the clang::tooling::CompilationDatabase seen in the diagram that is used in turn to initialize Clang itself, clang::tooling::ClangTool.
The CompilationDatabase contains the information on how to compile each of the source files derived from the compiler options like `-I` or `-std`.

The final initialization step before turning program control over to Clang is to set up the connection between the Clang library and the next stage of the architecture.
This connection takes the form of a Factory Method whose Product is a Command object from the eponymous pattern.
Those pattern realizations will be explained more in the pattern tutorial, but for now, the TreeParserAction creates a TreeParserConsumer that applies the TreeParserVisitor to each translation unit.
With all of these parts set up, the `main` function calls clang::tooling::ClangTool::run with the TreeParserAction factory which executes the first stage of the pipeline.

### Clang Processing Sequence

These are the complete sequence of steps for the Clang processing that were summarized in the preceding section:
1. Describe the application's command line objects with llvm:\:cl:\:opt and llvm:\:cl:\:list objects.  `cppuml` defines these as static objects in **main.cpp**.  These objects transparently register themselves with the LLVM option system for later use.
2. Initialize the LLVM library by creating an instance of llvm::InitLLVM at the beginning of `main()`.  It is defined as an automatic variable to clean up after itself at the end of the program.  It consumes the command line argument vector itself separately from the processing associated with the preceding step.
3. Tell the LLVM how to produce the help output described in the command line option setup, specifically to only give the `cppuml` options, by calling llvm:\:cl:\:HideUnrelatedOptions with the `cppuml` option category.
4. Use the object's static factory to create an instance of the clang::tooling::CommonOptionsParser to provide the command line argument vector to the Clang tool.  This is returned as a pointer wrapped in the LLVM de facto optional container so that it will also be cleaned up when `main()` exits.
5. Pause from the Clang initialization to populate the UMLConfig object with the configuration from the command line arguments in the `processCPPUMLArguments()` method.  UMLConfig will be described with the next stage.
6. Create the Clang tool itself by constructing a clang::tooling::ClangTool with the data now present inthe CommonOptionsParser.  The compilations argument contains the description of which files to parse and how, and the path list says where to find the files.
7. Provide the ClangTool with the factory that enables Clang to pass the AST on to the next stage as an instance of TreeParserAction..
8. Create an instance of our TreeParserVisitor AST processor that will be used indirectly by TreeParserAction via `TreeParserActionFactory`.
9. Finally turn over control to the ClangTool by calling `run()`.

The remainder of `main()`  runs the third stage of the application in UMLExporter.

### Output Data - AST

The Clang classes that have direct relationships to the AST data structure are buried more deeply in the Clang library than the header files used by an application will show.
We're also only interested in the AST classes that are used by `cppuml`, so the diagram of those classes is part of Figure 4 below.
The AST classes shown here are also the classes that are used directly by TreeParserVisitor.
There are many other AST classes used by the code that supports TreeParserVisitor that are not picked up by this diagram.

Those primary AST classes are:
- Decl is the root of the type declarations that are the foundation of cppuml's implementation of TreeParserVisitor.  While the visitor can be set to go to every declaration, expression, statement, etc., in the AST, cppuml uses the Decl objects as its entry points and then drives deeper into the Decls' contents on its own.  This is in opposition to the approach of visiting every AST node directly and then reconstructing their relationships.  Cppuml doesn't use Decl directly, but its subtypes, primarily:
  - CXXRecordDecl describes C++ classes and structs.  These declarations are the point from which the program discovers methods, attributes, generalizations, and all of the other relationships.
  - NamespaceDecl describes just namespaces and their containment relationships including ownership of all of the CXXRecordDecls.
  - FunctionDecl describes the bodies of all of the functions including methods.  The methods are reconnected to their owning classes, and non-methods are placed into utility classes since UML doesn't recognize the existence of free functions.  In contradiction of my statement above, cppuml reconnects functions found by directly visiting FunctionDecl.  This is done because, for reasons not quite clear to this outsider, function bodies are not always visible in the CXXRecordDecl instances that TreeParserVisitor sees first.
- RawComment is accessed from the CXXRecordDecl and FunctionDecl visit functions.  Cppuml examines these to find header comments for the diagram and additional cppuml configuration settings.
- FullSourceLoc and SourceRange are used for a variety of reasons to identify the source code locations of the various elements.

## Tree Parser Visitor

### Visitor Class

TreeParserVisitor is not only the central class of the TreeParserVisitor stage, but the only class of that stage.
Its interface is derived from Clang's RecursiveASTVisitor template.
It defines all of the Visit functions, which are the connection point from the Clang stage.
RecursiveASTVisitor defines Visit functions for every node in the AST, but TreeParserVisitor uses only three that access the concepts of direct interest to the UML model.
These are VisitNamespaceDecl, VisitCXXRecordDecl and VisitFunctionDecl.
RecursiveASTVisitor's traversal machinery generally visits these respective types in the order that they appear in the code, so TreeParserVisitor will see namespaces first, followed by structs and classes, and finally functions.
I say "generally" because the complexity of C++ syntax allows for partial declarations to be encountered before their dependent declarations.
Then to deal with that there is additional management functionality built into the visit functions that will be described in more detail in tutorials 7 and 8.
I made the decision to use only three visit functions because the content required for the UML model is directly accessible from those three declarations, and because filling TreeParserVisitor with all of the possible visit functions that would otherwise be needed and performing the data management to connect a declaration parsed in one function with its related declarations out of other visit functions seemed unnecessarily complex.

Since TreeParserVisitor only uses three visit functions, two of those functions have larger parsing responsibilities than just the declaration in the function name.
VisitNamespaceDecl is the simplest of the three, and only creates a UML::Packages::Package for each namespace.
The Packages are appropriately inserted into the UML Package hierarchy.
There is only one Package hierarchy in cppuml, with all named but parent-less Packages defined to be children of an explicit global namespace Package.
VisitCXXRecordDecl is the most complex of the three visit functions since it parses the internal structure of each class, and also manages the aforementioned complexity of handling partial definitions.
It creates a UML::StructuredClassifiers::Class for each struct or class definition, and inserts that into the type's parent Package or Class, or the global Package.
Then it delegates to supporting functions to parse the classes inheritance relationships, template parameters, friends, attributes and operations.
Finally, VisitFunctionDecl is the longest of the three functions for all of the different ways that functions can be described in the AST, but conceptually simpler than VisitCXXRecordDecl since it just parses function bodies.
It attaches the function body to the declaration previously found for it by VisitCXXRecordDecl, and if the function is not a method to a utility class.
The utility class is used because UML does not model non-class functions, but, particularly for sequence diagrams, we want to be able to refer to them.
VisitFunctionDecl was also a much later addition to cppuml than the other two visit functions.
I originally thought that I would parse the function bodies during the operation processing in VisitCXXRecordDecl, but realized during testing that this was not possible because of the possibility of separation of class definitions from function bodies in different translation units.
Of course, that approach also misses the non-method functions.

There is one exception to the rule that the Clang stage drives the production of the UML model in TreeParserVisitor.
At the end of this stage, after Clang has returned control back to cppuml, the main function must call the TreeParserVisitor::resolveGeneralizations.
Within any single translation unit, there are generalization relationships that are not visible.
Once all of the disparate branches of the generalization relationships are discovered across all of the translation units, resolveGeneralizations connects all of the loose ends into a single inheritance structure for each type family.

As long as they are, the class and function visit functions are too short to do all of the work for their respective declarations.
Most of that work is delegated to a large number of supporting functions outside of TreeParserVisitor.

![Figure 4 AST Visitor Stage structure](figures/1-Architecture/1.2-Architecture-Stage2.png)**Figure 4** [`Note 4`]

### Supporting Functions

TreeParserVisitor delegates most of the detail work of parsing types and other elements to a large collection of standalone supporting functions while retaining control of the overall traversal process.
These are gathered into six groups of related functions.
These groups of functions are in their own namespaces, but not classes.
There are three reasons for this:
- There are too many of these functions to leave all in TreeParserVisitor.  Before I refactored them into their groups, the TreeParserVisitor class definition ran to a couple of thousand lines.
- All of these functions are stateless.  If they were put in a class they would all be best implemented as static functions anyway.
- There are many functions among these groups that could be equally likely assigned to one of the other groups.  In other words, none of these groups are as strongly cohesive as is desirable for a good class.

The six function group namespaces are:
- TreeParserClass contains the first level behaviors delegated from TreeParserVisitor::VisitCXXRecordDecl for generalizations, attributes, friends, operators and template parameters.
- TreeParserComments handles the different uses of comments in cppuml.  There are two subgroups of functionality within this namespace.  Header comments for classes and functions that are directly copied into the diagram, but also used for embedding diagram configuration into the code.  Other comments are generated as part of the parsing process to contain C++ concepts that are not readily expressible in UML, even with stereotypes.
- TreeParserOperation functions support the foundation of function body descriptions in the UML model, which is more complicated than other UML elements like class relationships.
- TreeParserStatement contains individual functions for the 120 or so separate statement and expression nodes in the AST.  The TreeParserOperation functions use these functions to extract the statements of the function bodies in the AST.
- TreeParserTemplate contains the functions for managing sets of template parameters and for the bindings between template parameters and template arguments.
- TreeParserType has probably the largest function in cppuml, buildType, and its supporting functions for extracting type definitions where they appear in variable declarations, function parameters and other places where types are used as opposed to where they are declared.  In addition to matching the type description with the classes that make up the type, it also attaches the other type qualities like cardinality and volatility.

### Output Data - UML Model

As mentioned above, the single instance of TreeParserVisitor created by the main function is used by Clang to parse each translation unit's AST.
In doing so it accumulates all of that AST data into a single unified UML model of all of the provided code and isolates UMLExporter and any possible future downstream stages from Clang.
The UML model is stored in a set of classes that are derived automatically from the XML version of the UML specification that fully represent the entire UML metamodel, all contained in the many sub-packages of the UML package.
Being derived directly from the metamodel in the UML specification makes these classes an ideal intermediate data structure since it is very stable, having experienced few modifications over many years.
A subset of those classes are used by cppuml, the classes necessary for class and sequence diagrams.
A further subset of that subset as used directly by TreeParserVisitor is shown in Figure 4 as an introduction.
These classes and their generation will be explained in more detail in tutorials 4 and 5.

There are a few points that are worth making about the use of the metamodel at this introductory level:
- There is an effort always to use the least-derived class in the metamodel especially in utility classes.  This can be seen by UMLConfig's use of the root type of the metamodel, UML::CommonStructure::Element, and other classes from the CommonStructure package.
- Several of the core classes of the metamodel are used in cppuml by way of implementation classes defined by cppuml such as ClassImpl and OperationImpl.  These implementation classes are only known to TreeParserVisitor and its support functions, and not to UMLExporter.  They are used to provide access to otherwise protected modifier functions.  They also point the way to future improvements possible in the generation of the metamodel classes.
- In the UML metamodel there is a single UML::Packages::Stereotype class defined, but no classes for any of the common stereotypes that you may have encountered in UML model creation.  This is because stereotypes are defined as a means of assigning domain-specific qualities to UML model elements, and it is therefore up to each realization of the UML metamodel, e.g., cppuml, to define its own Stereotypes.  These derived types of UML::Packages::Stereotype are shown at the bottom of Figure 4.  An example of where these Stereotypes are used by cppuml's models is StereotypeVirtual, which is used to assign the «virtual» stereotype to many of the realization relationships in the diagram.  Note that not every model-specific quality is represented in this way.  There are some C++ language features, like labels that are drawn with UML comments instead.  Labels are represented this way because they are associated with lines of code which are themselves not part of the UML metamodel.

At the end of the TreeParserVisitor stage, this unified UML model is retrieved from TreeParserVisitor via the getNamespaces and getClasses methods.  The std::vectors of Namespace and Class objects from these accessors are provided as constructor arguments to the interface class of the final cppuml stage, UMLExporter.

## UML Exporter

### UML Exporter Classes

Separating the exporting functionality into a separate final stage allows many different diagrams to be produced without the need to reexamine the AST for each one.
PlantUMLExporter is the entry class for this final stage of cppuml, shown in Figure 5.
That class is the Envelope participant of an instance of the Envelope/Letter C++ idiom as documented by [Coplien92].
The other participants in the pattern are three Letter classes, each one responsible for producing a different type of diagram:  class, sequence or generalization, which is a class diagram focusing just on inheritance relationships.
The pattern itself and its usage here will be more completely described in tutorial 3.
For now, PlantUMLExporter stores the UML model provided to it on construction from the output of TreeParserVisitor.
Based on the configuration in UMLConfig it determines which diagrams must be drawn and instantiates appropriate Letter classes for each requested diagram.
It then iterates through those Letter classes directing them to write their diagrams with the content of the UML model.
Those diagram types will be explained in more detail in tutorials 12 through 14.

![Figure 5 UML Exporter Stage structure](figures/1-Architecture/1.3-Architecture-Stage3.png)**Figure 5** [`Note 5`]

# Conclusion

This introduction covers the overall structure of cppuml as three separate stages in a *pipes-and-filters* architecture:  Clang produces a ASTs from source code, TreeParserVisitor produces a single UML model from the ASTs, and UMLExporter produces one or more diagrams from that model.
The following tutorials will examine the structure and behavior of those stages in more detail, but the essential idea to take forward from this tutorial is that cppuml works by transforming the code through stable intermediate forms that decouple the different types of work from each other rather than coupling the diagram rendering directly to parsing.

---

#### References

[Buschmann96] Buschmann, Frank, Regine Meunier, Hans Rohnert, Peter Sommerlad, and Michael Stal. *Pattern-Oriented Software Architecture, Volume 1: A System of Patterns*. Chichester, UK: John Wiley & Sons, 1996. See especially the “Pipes and Filters” architectural pattern discussion in the Architectural Patterns section. ISBN 978-0-471-95869-7.

[Coplien92] Coplien, James O. *Advanced C++ Programming Styles and Idioms*. Reading, Mass.: Addison-Wesley Publishing Company, 1992. Reprint with corrections. See especially the discussion of the “Envelope/Letter” idiom. ISBN 978-0-201-54855-6.

#### Abbreviations

- `API` - Application Programming Interface
- `AST` - Abstract Syntax Tree
- `clang` / `Clang` - Compiler front end for C-family languages, part of the LLVM project
- `LLVM` - Low Level Virtual Machine - not commonly used in modern references
- `RAII` - Resource Acquisition Is Initialization
- `UML` - Unified Modeling Language
- `XML` - eXtensible Markup Language

#### Notes
1.  Clang will generate an AST even if the code provided does not fully compile.  It will, of course, generate all of the compiler errors that a normal compilation will generate, but as much meaning as it can extract from the code it will put into an AST.  This allows `cppuml` to be used on partially implemented code.

2.  Figure 2 `cppuml` arguments:
    ```
    --diagram=class
    --classes=TreeParserVisitor,TreeParserConsumer,TreeParserAction,UMLConfig,UMLExporter,PlantUMLClassLetter,PlantUMLExporter,PlantUMLGeneralizationLetter,PlantUMLSequenceLetter
    --output=0.0-Architecture.puml
    --skip-std-objects
    --no-operation-block=UMLConfig
    "$CPPUML_ROOT"/src/*.cpp
    -- 
    -I "$CPPUML_ROOT/inc"
    -I "$CPPUML_ROOT/support/UMLMetamodel"
    -I /usr/lib/llvm-18/include
    -std=gnu++2b
    -fparse-all-comments

3. Figure 3 `cppuml` arguments:
    ```
    --diagram=class
	--classes=llvm::InitLLVM,clang::tooling::CommonOptionsParser,clang::tooling::ClangTool,TreeParserConsumer,TreeParserAction
	--output=1.1-Architecture-Stage1.puml
	--draw-packages
	--scale-diagram=0.75
	--skip-std-objects
	--no-operation-block=UMLConfig
	--operation-parameters
    "$CPPUML_ROOT"/src/*.cpp
    -- 
    -I "$CPPUML_ROOT/inc"
    -I "$CPPUML_ROOT/support/UMLMetamodel"
    -I /usr/lib/llvm-18/include
    -std=gnu++2b
    -fparse-all-comments

4. Figure 4 `cppuml` arguments:
    ```
    --diagram=class
    --classes=TreeParserVisitor,TreeParserConsumer,ClassRecord,NamespaceRecord,DummyEndpointRecord,SourceSpanKey,StereotypeVirtual,StereotypeUnion,StereotypeImplicit,StereotypeFriend,StereotypeMutable,StereotypeConst,StereotypeVolatile,StereotypeLValueRefQualified,StereotypeRValueRefQualified,StereotypeVariadic,StereotypeVisibility,UMLConfig
    --output=1.2-Architecture-Stage2.puml
	--draw-packages
	--scale-diagram=0.6
	--skip-std-objects
	--no-operation-block=UMLConfig
	--operation-parameters
    "$CPPUML_ROOT"/src/*.cpp
    -- 
    -I "$CPPUML_ROOT/inc"
    -I "$CPPUML_ROOT/support/UMLMetamodel"
    -I /usr/lib/llvm-18/include
    -std=gnu++2b
    -fparse-all-comments

5. Figure 5 `cppuml` arguments:
    ```
    --diagram=class
    --classes=UMLExporter,PlantUMLExporter,UMLLetter,PlantUMLClassLetter,PlantUMLGeneralizationLetter,PlantUMLSequenceLetter
    --output=1.3-Architecture-Stage3.puml
    --draw-packages
    --scale-diagram=0.9
    --skip-std-objects
    --no-operation-block=UMLConfig
    --operation-parameters
    "$CPPUML_ROOT"/src/*.cpp
    -- 
    -I "$CPPUML_ROOT/inc"
    -I "$CPPUML_ROOT/support/UMLMetamodel"
    -I /usr/lib/llvm-18/include
    -std=gnu++2b
    -fparse-all-comments
