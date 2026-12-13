Lexora Compiler

A Multi-Language Compiler Project for C, C++, and Java

Lexora is a Compiler Construction Lab project developed to demonstrate compiler design concepts through C, C++, and Java language support.

The project combines compiler construction modules with a web-based coding interface. It aims to provide source code editing, compilation, execution, custom input handling, syntax analysis, semantic analysis, Abstract Syntax Tree (AST) construction, symbol table management, and Three-Address Code (TAC) generation.

Features

Support for C, C++, and Java.

Web-based code editor using Monaco Editor.

Language selection.

Custom input (stdin) support.

Code compilation and execution.

Syntax error reporting.

Abstract Syntax Tree (AST) generation.

Symbol table management.

Semantic analysis.

Three-Address Code (TAC) generation.

Runtime execution support.

Supported Languages

Language

Compiler

C

GCC

C++

G++

Java

Java Compiler (javac)

Compiler Architecture

The Lexora compiler follows these major stages:

Lexical Analysis – Converts source code into tokens.

Syntax Analysis – Checks source code against grammar rules.

Abstract Syntax Tree – Represents the program structure.

Symbol Table – Stores variable information and scope details.

Semantic Analysis – Checks semantic errors.

Three-Address Code Generation – Generates intermediate code.

Runtime Execution – Executes the program and displays output.

Technologies Used

Frontend

React.js

Vite

Monaco Editor

JavaScript

CSS

Backend

Node.js

Express.js

CORS

Child Process Execution API

Compiler Technologies

C

C++

Java

GCC / G++

Flex

Bison

Development Tools

MSYS2 UCRT64

Visual Studio Code

Git and GitHub

Project Structure

lexora-compiler/
│
├── frontend/
│   └── src/
│       └── App.jsx
│
├── backend/
│   └── server.js
│
├── languages/
│   ├── c/
│   │   ├── ast/
│   │   ├── lexer/
│   │   ├── parser/
│   │   ├── semantic/
│   │   ├── symbol_table/
│   │   └── tac/
│   │
│   ├── cpp/
│   │   ├── ast/
│   │   ├── lexer/
│   │   ├── parser/
│   │   ├── semantic/
│   │   ├── symbol_table/
│   │   └── tac/
│   │
│   └── java/
│       ├── ast/
│       ├── lexer/
│       ├── parser/
│       ├── semantic/
│       ├── symbol_table/
│       └── tac/
│
├── languages/runtime/
│
├── .gitignore
└── README.md

Development Environment

The project is developed on Windows using MSYS2 UCRT64 and Visual Studio Code.

Required software:

Node.js and npm

GCC and G++

Java JDK

Git

MSYS2 UCRT64

Verify the compiler installations:

gcc --version
g++ --version
javac -version
java -version
node --version
npm --version

Installation and Setup

1. Clone the Repository

git clone https://github.com/sayma29/lexora-compiler.git
cd lexora-compiler

2. Setup Backend

cd backend
npm install
node server.js

The backend server runs at:

http://127.0.0.1:5000

3. Setup Frontend

Open another terminal:

cd frontend
npm install
npm run dev

Open the frontend in your browser:

http://localhost:5173

Running the C Compiler Pipeline

Build the C compiler from the repository root:

gcc -std=gnu11 -Wall -Wextra \
-o languages/c/c_compiler.exe \
languages/c/lexer/c_lexer_main.c \
languages/c/lexer/c_lexer.c \
languages/c/parser/c_parser.tab.c \
languages/c/ast/c_ast.c \
languages/c/symbol_table/c_symbol_table.c \
languages/c/semantic/c_semantic.c \
languages/c/tac/c_tac.c \
languages/runtime/runtime.c

Run a test program:

./languages/c/c_compiler.exe languages/c/parser/test_if_else.c

Development Progress

Module

Status

Project structure

Completed

React frontend

Implemented

Monaco code editor

Implemented

Backend API

Implemented

C native compilation and execution

Working

C Lexer and Parser integration

Working

C AST generation

Working

C Symbol Table

Working

C Semantic Analysis

Working

C TAC Generation

Working

C Runtime Execution

Tested

C++ compiler pipeline

Integration and verification ongoing

Java compiler pipeline

Integration and verification ongoing

Full frontend integration with Lexora pipelines

In progress

Final integration testing

Pending

Team Members

Sayma Rahman

Md Salman

Repository

Lexora Compiler – GitHub Repository

Academic Project

Developed as part of the Compiler Construction Lab course for the B.Sc. in Computer Science and Engineering program at Metropolitan University.
