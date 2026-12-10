# Lexora Compiler

## Design and Implementation of a Mini Programming Language Compiler Using Flex and Bison

Lexora is a Compiler Construction Lab project that aims to design and implement a mini programming language compiler using **Flex and Bison**. The project follows the language specification and requirements provided in the course project manual.

The compiler performs lexical analysis, syntax analysis, abstract syntax tree construction, symbol table management, semantic analysis, and three-address code generation, paired with a backend interface and multi-language resources.

---

## Project Objectives

- Implement a lexical analyzer using Flex.
- Develop a parser using Bison.
- Construct an Abstract Syntax Tree (AST).
- Implement a symbol table with nested scope management.
- Perform semantic analysis and error detection.
- Generate Three-Address Code (TAC).
- Provide backend integration and language support resources.

---

## Supported Language Features

### Data Types
- `int`
- `float`
- `bool`

### Control Statements
- `if`
- `if-else`
- `while`

### Operators

| Category | Operators |
| :--- | :--- |
| **Arithmetic** | `+`, `-`, `*`, `/`, `%` |
| **Relational** | `<`, `>`, `<=`, `>=`, `==`, `!=` |
| **Logical** | `&&`, `\|\|`, `!` |
| **Assignment** | `=` |

### Other Features
- Variable declaration and assignment
- Boolean literals (`true`, `false`)
- Print statements
- Nested blocks and scope management
- Single-line and block comments

---

## Compiler Architecture

```text
Source Code
    │
    ▼
Lexical Analyzer (Flex)
    │
    ▼
Syntax Analyzer (Bison)
    │
    ▼
Abstract Syntax Tree (AST)
    │
    ▼
Symbol Table
    │
    ▼
Semantic Analyzer
    │
    ▼
Three-Address Code (TAC)
