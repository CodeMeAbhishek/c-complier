# Educational C Compiler Lab

This repository contains two complementary implementations that demonstrate the first stages of a C compiler:

1. **`compiler.c`** – a single-file walkthrough that automatically performs lexical, syntax, and semantic analysis on a given file and prints every intermediate step (great for classroom demos).
2. **Modular pipeline (`compiler_simulation.c` + `analysis/`, `headers/`)** – a menu-driven simulator that lets students run the phases independently while reusing shared lexer/parser/semantic modules.

Both versions use arrays, stacks, and linked lists to highlight core data-structure concepts.

---

## Repository Layout

| Path | Description |
|------|-------------|
| `compiler.c` | Self-contained “press run” demo that now accepts a file path argument. |
| `compiler_simulation.c` | CLI menu that wires the modular lexer, parser, and semantic analyzer together. |
| `analysis/` | Source for reusable modules (`lexer.c`, `parser.c`, `semantic.c`, `stack.c`, `symbol_table.c`). |
| `headers/` | Headers for the analysis modules. Remember to add this directory to your include path. |
| `tests/` | Sample C programs (`test_input.c`, `test_semantic_errors.c`, etc.) used during demonstrations. |
| `bin/` | Compiled executables are stored here (`compiler.exe`, `compiler_simulation.exe`). |
| `README.md` | This guide. |

---

## Prerequisites

- GCC or any C99-compatible compiler (commands below assume GCC on Windows PowerShell).
- Basic command-line familiarity.

---

## Building the Executables

### 1. Single-file demo (`compiler.c`)

```powershell
cd "C:\NUV\DS\Final Project in C"
gcc compiler.c -o bin\compiler.exe
```

### 2. Modular simulation

```powershell
cd "C:\NUV\DS\Final Project in C"
gcc compiler_simulation.c `
    analysis\lexer.c analysis\parser.c analysis\semantic.c `
    analysis\stack.c analysis\symbol_table.c `
    -Iheaders -o bin\compiler_simulation.exe
```

> The backticks above are PowerShell line continuations; you can also write the command on one line.

---

## Running the Tools

### Quick walkthrough (educational demo)

**Basic Usage:**
```powershell
# Navigate to project directory
cd "C:\NUV\DS\Final Project in C"

# Run compiler on a file in the current directory
.\bin\compiler.exe test_program.c

# Run compiler on a file in the tests folder
.\bin\compiler.exe tests\test_input.c

# Run compiler on a file with full path
.\bin\compiler.exe "C:\path\to\your\file.c"
```

**What it does:**
- Accepts any `.c` file as a command-line argument
- Automatically performs all three phases (Lexical → Syntax → Semantic)
- Prints each phase in order with `[OK]`, `[ERROR]`, and `[WARNING]` markers
- Automatically builds and traverses the symbol table, then frees all memory
- Shows detailed token-by-token processing and stack operations

**Error Handling:**
```powershell
# If no file is provided, shows usage message
.\bin\compiler.exe
# Output: Error: Please provide a file path as argument.
#         Usage: .\bin\compiler.exe <file_path>

# If file doesn't exist, shows error
.\bin\compiler.exe nonexistent.c
# Output: Error: Cannot open file 'nonexistent.c'
```

**Examples:**
```powershell
# Analyze the main test program
.\bin\compiler.exe test_program.c

# Analyze comprehensive test file
.\bin\compiler.exe tests\test_input.c

# Analyze file with semantic errors (to see error detection)
.\bin\compiler.exe tests\test_semantic_errors.c

# Analyze your own C file
.\bin\compiler.exe my_program.c
```

### Menu-driven simulator

**Basic Usage:**
```powershell
# Navigate to project directory
cd "C:\NUV\DS\Final Project in C"

# Run the simulator
.\bin\compiler_simulation.exe
```

**Interactive Menu:**
```
========================================
      Mini C Compiler Simulation
========================================
Current File: test_input.c
----------------------------------------
1. Select Input File
2. Lexical Analysis
3. Syntax Analysis
4. Semantic Analysis
5. Exit
========================================
Enter choice:
```

**How to use:**
1. **Select Input File (Option 1):**
   - Enter the filename when prompted (e.g., `test_program.c` or `tests\test_input.c`)
   - The file path is relative to the current directory

2. **Run Individual Phases:**
   - **Option 2 (Lexical Analysis):** Tokenizes the file and shows all tokens
   - **Option 3 (Syntax Analysis):** Checks for syntax errors (brackets, semicolons)
   - **Option 4 (Semantic Analysis):** Checks variable declarations and usage

3. **Exit (Option 5):** Quits the program

**Example Session:**
```powershell
.\bin\compiler_simulation.exe
# Enter choice: 1
# Enter filename: test_program.c
# Enter choice: 2    # Run lexical analysis
# Enter choice: 3    # Run syntax analysis
# Enter choice: 4    # Run semantic analysis
# Enter choice: 5    # Exit
```

**Note:** The simulator uses the file path you specify in option 1 for all subsequent phase analyses.

---

## Running from Different Directories

### Using Relative Paths

If you're in a different directory, you can still run the compiler:

```powershell
# From project root
.\bin\compiler.exe test_program.c

# From tests directory
cd tests
..\bin\compiler.exe test_input.c

# From parent directory
cd ..
"C:\NUV\DS\Final Project in C\bin\compiler.exe" "Final Project in C\test_program.c"
```

### Using Absolute Paths

You can use full paths to files anywhere on your system:

```powershell
.\bin\compiler.exe "C:\Users\YourName\Documents\mycode.c"
```

### Adding to PATH (Optional)

To run the compiler from anywhere without specifying the full path:

1. Add the `bin` folder to your system PATH, or
2. Create an alias in PowerShell:
```powershell
# In PowerShell profile
Set-Alias compiler "C:\NUV\DS\Final Project in C\bin\compiler.exe"

# Then use from anywhere:
compiler myfile.c
```

---

## Troubleshooting

### "Cannot open file" Error

**Problem:** The compiler can't find the file you specified.

**Solutions:**
- Check that the file path is correct (use quotes if path contains spaces)
- Use forward slashes or escaped backslashes: `tests/test_input.c` or `tests\\test_input.c`
- Verify the file exists: `Test-Path test_program.c`
- Use absolute path if relative path doesn't work

### "compiler.exe not recognized" Error

**Problem:** PowerShell can't find the executable.

**Solutions:**
- Make sure you're in the project directory
- Use `.\bin\compiler.exe` (with `.\` prefix) instead of just `compiler.exe`
- Verify the file exists: `Test-Path bin\compiler.exe`
- Recompile if the executable is missing

### File Path with Spaces

If your file path contains spaces, always use quotes:

```powershell
# Correct
.\bin\compiler.exe "my program.c"
.\bin\compiler.exe "C:\My Files\code.c"

# Incorrect (will fail)
.\bin\compiler.exe my program.c
```

### Compilation Errors

If you get compilation errors when building:

- Make sure GCC is installed: `gcc --version`
- Check that all source files are in the correct directories
- Verify include paths are correct (use `-Iheaders` for modular build)

---

## Sample Programs

- `test_program.c` – small program used by the single-file demo.
- `tests/test_input.c` – comprehensive sample covering loops, functions, arrays, macros, etc.
- `tests/test_semantic_errors.c` – purposely broken code that triggers semantic warnings.

Feel free to copy or extend these files when experimenting with the analyzers.

---

## Known Limitations / Follow-up Items

- `compiler.c` → `isStringLiteral()` currently checks for `'\` (backslash) instead of an actual single quote, so character/quoted literals beginning with `'` are still flagged as identifiers. Replace the check with `str[0] == '\''`.
- String literals are not tokenized as atomic units; the lexer splits `"Even index"` into multiple identifiers because it terminates tokens on whitespace rather than quotes. This affects both `compiler.c` and the modular lexer.
- The manual tokenizer also classifies only integer literals correctly; floating-point numbers and hexadecimal constants are reported as identifiers.
- `analysis/symbol_table.c` returns `0` when the symbol table is full or memory allocation fails, but callers treat any value other than `-1` as success. Consider propagating the failure so semantic analysis can report it.
- None of the analyzers understand scopes or function prototypes yet, so redeclarations in different blocks trigger duplicate warnings.
- Token capacity (`Token tokens[500]` in `compiler.c`) is fixed; running the demo on larger files may overflow the token array or stack buffers.

Contributions or classroom exercises can focus on improving any of the above areas.

---

Happy compiling, and enjoy exploring how arrays, stacks, and linked lists cooperate inside a compiler pipeline!
