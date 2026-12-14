# CLI Calculator

A simple command-line calculator written in C. It parses and evaluates arithmetic expressions with `+`, `-`, `*`, `/` and parentheses.

## Features

- Integer arithmetic with operator precedence (`*`, `/` before `+`, `-`)
- Parentheses support
- Recursive descent parser
- Dynamic token array (grows as needed)
- Basic error reporting with token positions

## Build

Run:

    make

This compiles `main.c`, `parser.c`, and `tokenarr.c` into object files (`.o`) and links them into the `cli-calc` binary.

To clean build artifacts:

    make clean

## Usage

Run:

    ./cli-calc "25 + 4 * 4 - 3"

Note: Always wrap the expression in quotes. Shells like `fish` or `bash` treat `*`, `?`, `[`, `]` as wildcards and may try to expand them before the program sees them.

Examples:

    ./cli-calc "2 + 3 * 4"        # 14
    ./cli-calc "(2 + 3) * 4"      # 20
    ./cli-calc "25 + 4 * 4 - 3"   # 38

## Key Concepts

### Pointers and Memory Allocation

C has no garbage collector — every allocation must be freed manually.

- `malloc` allocates memory on the heap; `free` releases it.
- `realloc` resizes an existing allocation.
- Always check `malloc`/`realloc` return values for `NULL`.
- Pointer arithmetic moves by `sizeof(*ptr)` bytes, not by 1 byte.
  - `char *` advances 1 byte.
  - `char **` advances `sizeof(char *)` bytes (8 on 64-bit).
- Double pointers (`char **`) are used to let a function modify a pointer owned by the caller. In this project, `tokenize(char **expr)` advances the original cursor so the next call continues where the previous one stopped.
- `(*expr)++` advances the cursor (the `char *` stored inside `*expr`), while `expr++` advances the address of the cursor itself — usually a bug.

### Dynamic Array

The token array (`TokenArray`) grows dynamically:

- Starts with a small capacity.
- When `size == capacity`, capacity is doubled via `realloc`.
- `push_back` appends a new `Token` and increments `size`.
- `freeTokenArray` releases the heap memory when done.

This is the standard pattern for growable arrays in C, since the language has no built-in `vector`/`list`.

### Recursive Descent

The parser uses recursive descent, a top-down parsing technique where each grammar rule maps to a function:

    ParseExpr   ->  handles + and -   (lowest precedence)
    ParseTerm   ->  handles * and /   (medium precedence)
    ParseFactor ->  handles numbers and ( )  (highest precedence)

How precedence works:

- `ParseExpr` calls `ParseTerm` for its operands, so `*` and `/` are evaluated before `+` and `-`.
- `ParseFactor` handles numbers and parenthesized sub-expressions. Inside parentheses, it recursively calls `ParseExpr`, which allows nested expressions to reset precedence.

Example: `2 + 3 * 4`

1. `ParseExpr` gets `2` from `ParseTerm`.
2. Sees `+`, calls `ParseTerm` for the right side.
3. `ParseTerm` consumes `3 * 4` as `12`.
4. `ParseExpr` computes `2 + 12 = 14`.

The parser walks the token array using a `pos` index stored in `TokenArray`. Each function advances `pos` as it consumes tokens.
