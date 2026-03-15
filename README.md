# c8051-compiler

**Objective:** Investigating the design and implementation of a C-subset compiler specifically targeting the 8051 Microcontroller to analyse performance trade-offs in memory-constrained environments.

The 8051 has 128 bytes of on-chip RAM and a separate code/data address space, which means a lot of standard compiler assumptions go out the window. The goal is to understand exactly where those assumptions break and build something that accounts for them from the start.

---

## Current Status

- **Completed:** Lexical Analyzer and EBNF grammar.
- **In Progress:** Currently architecting AST node structures.
- **Up next:** Recursive-descent parser.

---

## Supported C Subset

- Types: `int`, `char`, `void`
- Control flow: `if`/`else`, `while`
- Functions: declaration and call (no recursion guarantees yet)
- Operators: `+ - * / == != < > <= >= ! =`
- No pointers, no floats, no structs

---

## Repository Layout

```
.
├── docs/
│   └── grammar.ebnf       # EBNF spec for the supported subset
├── include/
│   ├── lexer.h
│   └── ast.h
├── src/
│   ├── lexer.c
│   ├── ast.c              # stub -- in progress
│   └── main.c             # lexer test driver
├── tests/
│   └── sample.c           # test input
└── Makefile
```

---

## Building and Running

Requires `gcc` and `make`.

```bash
# build the lexer test binary
make

# run it against the sample input
./c8051_lex tests/sample.c
```

The output prints each token, its type, and the source line number.

```
line   3  int          'int'
line   3  IDENT        'add'
line   3  (            '('
...
```

To clean up:

```bash
make clean
```

---

## Notes

The EBNF grammar in `docs/grammar.ebnf` is the authoritative definition of what the compiler accepts. The lexer is hand-written (no Flex/Lex) to keep the toolchain dependency-free, which matters when the eventual target is a bare-metal 8051 build environment.
