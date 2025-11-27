## Mini C Compiler Simulation

This repository contains my Data Structures final project: a miniature C compiler front end implemented entirely in C. The goal is to demonstrate how lexical, syntax, and semantic analysis cooperate while keeping the code base approachable for academic submissions. Every phase prints its intermediate data so that evaluation panels can trace exactly what happens to the input program.

### Project Layout

```
analysis/          Core implementations for each compiler phase
headers/           Shared headers
compiler_simulation.c  Menu-driven driver that ties all phases together
semantic_main.c    Standalone entry point for semantic tests (optional)
test_input.c       Rich sample program covering most C constructs
test_semantic_errors.c Extra sample with intentional semantic issues
```

### Highlights

- Lexical analysis with token classification for keywords, operators, symbols, strings, chars, and numbers.
- Syntax checker that validates delimiters and semicolon placement while ignoring comments and preprocessor lines.
- Semantic analyzer with a lightweight symbol table to flag undeclared identifiers, duplicate declarations, and macro definitions.
- Stack implementation to visualize delimiter balancing and token history.
- Symbol table utilities (add, lookup, print, free) to inspect declarations after analysis.

### Build & Run Instructions

1. **Install prerequisites**
   - Windows: MinGW-w64 or TDM-GCC (ensure `gcc` is accessible in PowerShell / CMD).
   - Linux/macOS: default GNU toolchain (`build-essential` on Ubuntu, Xcode CLT on macOS).

2. **Compile the full simulator**  
   Run from the project root (`C:\NUV\DS\Final Project in C` in my setup):
   ```bash
   gcc compiler_simulation.c analysis/lexer.c analysis/parser.c analysis/semantic.c analysis/stack.c analysis/symbol_table.c -I headers -o mini_compiler
   ```
   - On Windows PowerShell, replace `./mini_compiler` with `.\mini_compiler.exe` when running.

3. **Launch the interactive CLI**
   ```bash
   ./mini_compiler          # Linux / macOS
   .\mini_compiler.exe      # Windows
   ```
   - Option `1`: enter or browse to the `.c` source file (default `test_input.c`).
   - Option `2`: lexical analysis (token stream + stack dump).
   - Option `3`: syntax analysis (delimiter/semicolon diagnostics).
   - Option `4`: semantic analysis (symbol table + undeclared usage report).
   - Option `5`: exit.

4. **Compile and run semantic-only driver (optional)**
   ```bash
   gcc semantic_main.c analysis/lexer.c analysis/semantic.c analysis/stack.c analysis/symbol_table.c -I headers -o semantic_cli
   ./semantic_cli test_input.c
   ```
   This is useful for demonstrations focused exclusively on semantic checks.

### Sample Workflow

1. Build the binary as shown above.  
2. Launch the simulator (`./mini_compiler` or `.\mini_compiler.exe`).  
3. Use option `1` to select `test_input.c` (covers loops, functions, arrays, pointers).  
4. Run options `2`, `3`, and `4` separately while capturing screenshots/logs for submission.  
5. Switch to `test_semantic_errors.c` to showcase error handling in evaluation demos.

### Testing Individual Components

- **Semantic only:** compile `semantic_main.c` with the `analysis/*.c` sources if you want to focus on semantic checks without the menu UI.
- **Custom inputs:** drop any `.c` file in the project root and point the simulator at it via option `1`.

### Extending the Project

- Add additional token classes (e.g., comments, preprocessor directives) in `analysis/lexer.c`.
- Enhance the parser to build an AST or handle scope-aware braces.
- Strengthen semantic checks with type inference, function prototypes, or scope stacks.
- Integrate a backend phase to emit intermediate code or assembly for educational purposes.

Feel free to adapt the code for coursework, demos, or experimentation. Contributions or suggestions are always welcome!

