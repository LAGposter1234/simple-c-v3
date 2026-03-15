# simple-c-v3
Simple C version 3.

## CHANGES
Argumented functions, Properly argumented function calls, typed variables, Alot.

The new types are:
### 1. char -> char
### 2. str -> char*
### 3. ints -> int*
### 4. float -> float

Yes, int never left, and now has a name, which is int.

# Simple C v3 Changes over v2 (summary ai generated, i aint typing allat)

## Lexer/tokens
- `T_COMMA` added
- `=`, `+`, `-`, `*`, `/` now properly lexed
- `"` strings instead of `'`
- Type keywords (`int`, `char`, `str`, `ints`, `float`) lex as `T_TYPE`

## Language features
- Typed variable declarations: `def int x;` → `int x;`
- Variable declarations with initial values: `def int x = "5";` → `int x = 5;`
- Type mapping via `getctype()`: `str` → `char*`, `ints` → `int*`, etc.
- Multi-arg function definitions: `fn add(a, b)` → `int add(int a, int b)`
- Multi-arg function calls: `printf("hi", x, y)`
- Assignment with expressions: `x = a + 5;`
- `if()`, `else()`, `elseif()` with raw condition passthrough
- `while()` loops
- `raw()` now handles nested parens

## Compiler
- Auto-invokes GCC after transpiling
- Cats then deletes the intermediate `.c` file
- `argc` and `fopen` error checking
- `free(src)` memory cleanup
- `strncpy` everywhere instead of `strcpy`
