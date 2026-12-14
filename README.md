# Lexora Compiler

**A Multi-Language Compiler Project for C, C++, and Java**

Lexora is a Compiler Construction Lab project developed by **Sayma Rahman** and **Md Salman** at Metropolitan University. It demonstrates core compiler-design concepts through separate C, C++, and Java compiler pipelines connected to a web-based coding interface.

## Features

- Supports C, C++, and Java.
- Monaco-based web code editor.
- Language selection.
- Custom standard input (stdin) support.
- Local code compilation and execution.
- Displays program output and compilation/runtime errors.
- Abstract Syntax Tree (AST) generation.
- Symbol table management.
- Semantic analysis.
- Three-Address Code (TAC) generation.
- Supports common control-flow constructs, including if/else, for, and while loops in the implemented language pipelines.

## Compiler Architecture

Each language has its own compiler modules:

1. **Lexical Analysis (Lexer):** Converts source code into tokens using Flex.
2. **Syntax Analysis (Parser):** Checks source code against grammar rules using Bison.
3. **Abstract Syntax Tree (AST):** Represents the program structure.
4. **Symbol Table:** Stores identifiers and scope-related information.
5. **Semantic Analysis:** Detects semantic issues such as undeclared and duplicate identifiers.
6. **Three-Address Code (TAC):** Generates an intermediate representation of the program.

The web interface sends the selected language, source code, and custom input to the local backend. The backend invokes the corresponding installed compiler/runtime and returns the result to the interface.

## Technologies Used

| Area | Technologies |
|---|---|
| Frontend | React, Vite, Monaco Editor, JavaScript, CSS |
| Backend | Node.js, Express.js, CORS |
| Compiler Construction | C, C++, Java, Flex, Bison |
| Native Toolchains | GCC, G++, Java JDK |
| Development Tools | MSYS2 UCRT64, Visual Studio Code, Git, GitHub |

## Project Structure

```text
lexora-compiler/
├── frontend/
│   └── src/
│       └── App.jsx
├── backend/
│   └── server.js
├── languages/
│   ├── c/
│   │   ├── ast/
│   │   ├── lexer/
│   │   ├── parser/
│   │   ├── semantic/
│   │   ├── symbol_table/
│   │   └── tac/
│   ├── cpp/
│   │   ├── ast/
│   │   ├── lexer/
│   │   ├── parser/
│   │   ├── semantic/
│   │   ├── symbol_table/
│   │   └── tac/
│   ├── java/
│   │   ├── ast/
│   │   ├── lexer/
│   │   ├── parser/
│   │   ├── semantic/
│   │   ├── symbol_table/
│   │   └── tac/
│   └── runtime/
└── README.md
```

## Requirements

- Node.js and npm
- GCC and G++
- Java JDK
- Flex
- Bison
- Git
- MSYS2 UCRT64

Verify the installations:

```bash
gcc --version
g++ --version
flex --version
bison --version
javac -version
java -version
node --version
npm --version
```

## Installation and Setup

### 1. Clone the Repository

```bash
git clone https://github.com/sayma29/lexora-compiler.git
cd lexora-compiler
```

### 2. Start the Backend

Open a terminal at the repository root:

```bash
cd backend
npm install
node server.js
```

The backend runs locally at:

```text
http://127.0.0.1:5000
```

### 3. Start the Frontend

Open a second terminal at the repository root:

```bash
cd frontend
npm install
npm run dev
```

Open the frontend URL shown in the terminal, normally:

```text
http://localhost:5173
```

Keep both servers running while using the application.

## How to Use

1. Select C, C++, or Java.
2. Write or edit the program in the code editor.
3. Enter required input in the **Custom Input (stdin)** box.
4. Click **Run Code**.
5. View the program output or error message in the output panel.

## Running the C Compiler Pipeline Separately

From the repository root, build the C compiler:

```bash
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
```

Run a sample program:

```bash
./languages/c/c_compiler.exe languages/c/parser/test_if_else.c
```

## Repository Branches

The project maintains separate development branches:

- **frontend:** React-based user interface.
- **backend:** Compiler implementations and local execution API.
- **main:** Project overview and shared repository entry point.

## Team Members

- Sayma Rahman
- Md Salman

## Academic Context

Developed as part of the **Compiler Construction Lab** course for the B.Sc. in Computer Science and Engineering program at **Metropolitan University**.

## Repository

[Lexora Compiler on GitHub](https://github.com/sayma29/lexora-compiler)
