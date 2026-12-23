# cppuml Tutorial Series

This series is titled **Outsiders Guide to AST** and covers a wide variety of topics related to implementing a command-line program based on the Clang AST.
The topics will include architecture, design, use of Clang and the AST and specific implementation concerns covering the full breadth of `cppuml`.
Each tutorial will be followed by a companion video covering the same material in the week after the tutorial's release.
Each tutorial will also be accompanied by its own [short series of tutorials on Substack](https://jonlindberg.substack.com/) exploring selected sub-topics in greater detail.

## Table of Contents

### Overview

- [Introduction](0-Introduction.md)
  - [Introduction Video](https://youtu.be/cfsEesOsAbI) (same material as above)
    - Figures
      - [Top-Level Architecture](figures/0-Introduction/0.0-Architecture.png)

### Application Structure

1. [Application Architecture](1-Architecture.md)
    1. [Application Architecture Video](https://youtu.be/GLcDK17dzIY)
        1. Figures
            1. [Component Stage 1](figures/1-Architecture/1.1-Architecture-Stage1.png)
            1. [Component Stage 2](figures/1-Architecture/1.2-Architecture-Stage2.png)
            1. [Component Stage 3](figures/1-Architecture/1.3-Architecture-Stage3.png)
    1. Architecture Sub-topics on [Substack](https://jonlindberg.substack.com/)
        1. [Annotated Architecture](https://jonlindberg.substack.com/p/cppuml-annotated-architecture?r=8gcd3e&utm_campaign=post&utm_medium=web&showWelcomeOnShare=true):  Consequences of the architectural decisions
        1. [Why `cppuml` Uses a Pipeline Architecture](https://jonlindberg.substack.com/p/12-why-cppuml-uses-a-pipeline-architecture?r=8gcd3e&utm_campaign=post&utm_medium=web&showWelcomeOnShare=true):  Contrasting the pipeline architecture to other possible application structures.
        1. [Model Fix-up Actions:  Describing parts of the model building process that cannot be performed strictly in sequence](https://jonlindberg.substack.com/p/13-model-fix-up-actions?r=8gcd3e)
        1. [Interpreting C++:  Building a consistent UML model from varying forms of syntax and their expressions in the AST](https://jonlindberg.substack.com/p/14-interpreting-c-asts-into-uml?r=8gcd3e)
        1. Adding a New Export Target:  Describing the process by which a new export target could be added to `cppuml` such as Mermaid files - *coming week of December 28, 2026*
        1. Why Sequence Diagrams Are Hard:  Describing the particular difficulties of reverse-engineering a dynamic sequence diagram from static C++ - *coming week of December 28, 2026*
        1. Fixing a Diagram Element:  Following the process of fixing a broken diagram element across the components of the `cppuml` architecture - *coming week of January 4, 2026*
        1. What I'd Redesign in `cppuml`:  Describing what I would change about the design of `cppuml` if I started over from the beginning - *coming week of January 4, 2026*
1. [Clang Tooling - Part 1](2a-ClangTooling.md)
    1.  Clang Tooling Video - Part 1 - coming soon
        1. Figures
            1. [Frontend Action](figures/2-ClangTooling/2.1-FrontendAction.png)
1. Clang Tooling - Part 2 - *coming week of January 4, 2027*
1. Use of Patterns - *coming week of January 18, 2027*
1. Use of UML Metamodel - *coming week of February 1, 2027*
1. Auto-generating the UML Metamodel - *coming week of February 15, 2027*
1. Application Configuration - *coming week of March 1, 2027*

### Converting the AST to UML

1. Namespaces and Element Identity
1. Extracting Classes
1. Extracting Types in the Dark Corners of C++
1. Extracting Operations
1. Extracting Statements and Expressions
1. Where the AST Doesn't Look Like C++

### Generating UML Diagrams from the UML Model

1. Exporting Class Diagrams
1. Exporting Sequence Diagrams
1. Exporting Inheritance-Focused Class Diagrams
1. Handling C++ Features Not Natively Expressed by UML
1. The Utility and Limits of Reverse-Engineered Diagrams

### Source Code Tour

1. Tour of the `src/` Directory
1. Coding Style
1. Regression Test Suite
1. Implicit Test Fixture
