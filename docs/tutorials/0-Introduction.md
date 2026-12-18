# Outsider's Guide to `Clang AST`

## Overview

This tutorial introduces a series of instructional documents and video tutorials on my experience building a tool for reverse-engineering UML diagrams from C++ code using the Clang tools.  A sample of the topics to be covered includes application architecture, use of Clang and LLVM and the vagaries of impedance matching C++ and UML.

(Find an abbreviation list at the end.)

### Why "Outsider"

The series is titled "Outsider's Guide to `Clang AST`" because I am not involved in any way with the Clang project nor have I used the Clang libraries in a professional context.  These tutorials capture my experience learning how to use the Clang libraries and collect a wide variety of information that does not appear in any one place.

I approach this task with a background as a practicing software engineer for more than 40 years.  The first 15 years I implemented user interface software, and the remaining time working on simulations and simulation frameworks, the vast majority of both using C++ in *nix environments.  In addition I have been a university instructor in several software engineering topics for more than 25 years.  The longest running course that I still teach is on software patterns, which will be one of the topics covered in this series.

The `cppuml` application that is the foundation of these tutorials grew out of a vanity project to satisfy three goals:
- Create a "simple" tool for reverse-engineering software diagrams from source code.  This was made possible by modern C++ compilers' production of a user-accessible AST, and imperative tools for UML diagram generation that have relatively complete support for UML syntax, PlantUML.  I first attempted to produce `cppuml` with gcc before transitioning to Clang when I found that accessing the information needed for sequence diagrams would be nearly impossible without learning the inner workings of gcc itself.  In addition, Clang publicly supports access to its AST, where access to the AST in gcc is incidental.
- Create a tool that produces diagrams based on a complete realization of the UML metamodel.  That is, not translating directly from C++ to PlantUML, but converting the C++ AST into a complete UML model and then translating that UML model to PlantUML syntax.  This serves two purposes:
  - Separating the concerns of aligning C++ with UML and of aligning UML with the subset provided by PlantUML.
  - Providing a UML model representation that can be used to generate additional diagram types or other export targets than PlantUML without the need to touch the AST again.  While that task is certainly not complete, the intention has been that as much information encoded in the AST as can be expressed in UML has been extracted.
- Transfer knowledge gained on the job using similar tools to something that could be a source of personal enjoyment.  If you're reading this, my assumption is that you also enjoy writing software purely for the joy of producing something interesting.

### Audience

The intended audience for these tutorials is the intermediate to advanced C++ developer -- someone who has used the language enough to be comfortable with its complexity, but doesn't necessarily know about all of the deep, dark corners of the language specification.  A good part of the journey of finalizing `cppuml` has been exploring some of those corners.

They are also intended for reader the reader who is interested in working with the Clang tools libraries.  Like many complex open source tools, the Clang tools have a more or less complete set of API documentation and some introductory material on the basic usage of the libraries, but little about the complete process.  These tutorials are intended to provide a thorough description of a complete application and its accompanying design decisions and implementation details all in one place with reference back to those APIs.

### What You Will Learn

What you should expect to learn over the course of these tutorials includes:
- How to build at least one kind of application based on the Clang libraries.  This includes things that I perceive as idiosyncrasies, but that surely have a sensible design rationale that I don't know, being an outsider.
- Overall application architecture and use of patterns.
- How to practically use the Clang AST -- even more idiosyncrasies here, more of which come from C++ itself.
- How to understand C++ code that is represented in the AST.
- The UML metamodel and representation of C++ in UML.
- The utility and practical limits of this kind of reverse engineering.
- Incidental software engineering topics like test generation and code style.
- Where and how new features will be added to `cppuml` such as improvements to the existing diagrams, new diagram types, and new export options.

### Why Not Just Ask ChatGPT/Claude/Gemini To Make A Diagram?

You can do this, and I have asked such tools to generate diagrams, particularly in the context of forward engineering.
They can do the job after a fashion, but I do not rely on them for a task like this regularly for three reasons:
1. Reproduceability:  GPT tools are designed with a certain amount of randomness such that they give varying responses each time that they are given the same prompt.  This is not what you want when reverse engineering a diagram from code.
2. Reliability:  Even with a carefully engineered prompt, they will try to fill in the gaps for code that they don't see, or elide content that they "decide" is not relevant.  With reference to the preceding item, they will not always do this in the same way.
3. Efficiency:  Why do we ask LLMs to write programs for us instead of just having the LLM do the task themselves?  The same reason that we wrote software before AI tools became widely available instead of just computing the answer ourselves.  The AI may work faster than we do, but still much less efficiently than a purpose-built program.

Having said this I can imagine someone carefully crafting a project configuration and associated prompts to make doing a task like this easier and more reproduceable, but probably not as efficient.

### Why does the AST traversal do more work than seems necessary to just make a diagram?

There are some places, such as extracting the bounds of an array to display as a class's attribute, where it might be easier to pull the source string from the AST and pass that to the diagram exporter.
Instead the traversal algorithm fully decodes the expression into the UML metamodel's ValueSpecification.
This is done because the goal of this program is not just to generate one or a couple of diagram types as simply as possible, but to generate as complete as possible of a full UML model representation of the code.
This decouples the AST extraction from the diagram generation allowing for more general output to other kinds of diagrams and other output targets.
It also opens the way for extracting other kinds of information directly from the UML model in ways that I have not yet anticipated.

---

## `cppuml`

I will wrap up this introduction with a brief overview of the `cppuml` application architecture.  The program is divided into three separate filter stages, each of which corresponds to one processing step.  The first stage contains the direct interaction with the Clang library embodied in the TreeParserAction class.  This has the straightforward task of connecting the application to the compiler and receiving the resulting AST.  It is an instance of the Factory Method, and Clang uses it to create a TreeParserConsumer for each translation unit.

The TreeParserConsumer and TreeParserVisitor are the core of the second stage.  The TreeParserConsumer receives the completed AST and hands it off to the TreeParserVisitor.  The latter class walks the AST structure, extracting the UML model.  It contains the three visit functions for the Clang NamespaceDecl, CXXRecordDecl and FunctionDecl classes.  These three functions delegate much of their work to a large number of non-class functions for parsing types, expressions, comments, etc.

Once the TreeParserVisitor has visited the AST for each translation unit, the resulting UML model is given to the UMLExporter.  Based on the configuration described by UMLConfig, it instantiates appropriate diagram generation classes that write the final PlantUML files.  These classes together are a realization of the Handle/Body and Virtual Constructor patterns.  There are separate PlantUML Letter classes for each of the three types of diagrams, class diagrams, sequence diagrams, and inheritance-only specializations of class diagrams.


This separation of concerns gives `cppuml` much of its structure, and the rest of this series will examine how each stage works in detail, where the design holds up well, and where the implementation becomes more complicated than it first appears.

![Figure 0.0 Top-level structure](figures/0-Introduction/0.0-Architecture.png)`Note 1`

---

#### Abbreviations

- `AST` — Abstract Syntax Tree
- `C++` — General-purpose programming language descended from C
- `clang` / `Clang` — Compiler front end for C-family languages, part of the LLVM project
- `gcc` — GNU Compiler Collection
- `LLVM` — Low Level Virtual Machine
- `UML` — Unified Modeling Language
- `*nix` — Unix-like operating systems

#### Production Notes

I am writing all of the text for these tutorials myself, but I am using ChatGPT as an editorial review.  So far I am ignoring more than half of its recommendations, otherwise my voice would disappear completely.

All of the diagrams found in the tutorials and presentations are generated with cppuml itself.  The command line options for each diagram are included in the notes.

#### Notes
1.  Diagram arguments:
    ````--diagram=class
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
