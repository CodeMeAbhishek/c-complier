# Mini C Compiler Simulation

This project is a simulation of the initial phases of a C compiler, specifically focusing on **Lexical Analysis** and **Syntax Analysis**. It demonstrates how a compiler reads source code, tokenizes it, and checks for basic syntax errors using a stack-based approach.

## Features

### 1. Lexical Analysis (Lexer)
- **Tokenization**: Reads C source code and breaks it down into tokens (Keywords, Operators, Symbols, Identifiers, Literals).
- **Line Tracking**: Tracks the line number for each token to provide accurate error reporting.
- **Memory Management**: Uses manual memory allocation (`malloc`/`free`) for robust token handling.

### 2. Syntax Analysis (Parser)
- **Line-Based Checking**: Analyzes code line-by-line to validate statements.
- **Delimiter Matching**: Uses a **Stack** data structure to ensure parentheses `()`, braces `{}`, and brackets `[]` are balanced and correctly nested.
- **Semicolon Validation**: Heuristically checks for missing semicolons at the end of statements, while intelligently ignoring:
    - Control structures (`if`, `for`, `while`, `else`, `case`, `default`)
    - Function definitions
    - Preprocessor directives (`#include`, `#define`)
    - Comments (`//`, `/*`)

## File Structure

- **`lexer.c` / `lexer.h`**: Implementation of the Lexical Analyzer. Handles file reading and token generation.
- **`stack.c` / `stack.h`**: Implementation of the Stack data structure. Used for storing tokens and managing delimiter matching.
- **`parser.c`**: The main driver program. Orchestrates the analysis, uses the Lexer to get tokens, and performs Syntax Analysis logic.
- **`test_input.c`**: A sample C file containing various constructs (loops, functions, arrays, pointers) to test the compiler's capabilities.

## How to Compile and Run

You can compile the project using a C compiler like `gcc`.

### Compile
```bash
gcc parser.c lexer.c stack.c -o parser
```

### Run
```bash
./parser
```

The program will default to checking `test_input.c`. You can modify `parser.c` or the input file to test different code.

## Example Output

```text
Checking syntax for file: test_input.c
No syntax errors found!
```

If errors are present:
```text
Checking syntax for file: test_input.c
Error: Missing semicolon at line 15
Error: Unmatched '}' at line 22
Found 2 syntax errors.
```
