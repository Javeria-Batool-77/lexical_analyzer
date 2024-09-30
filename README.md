# Lexical Analyzer

A small C++ lexical analyzer that reads a source file and breaks it into
tokens — keywords, identifiers, numbers, string/char literals, operators,
and punctuators — printing each with its position in the source.

## Supported tokens

| Category | Examples |
|---|---|
| Keyword | `if`, `else`, `while`, `int`, `float`, `return`, `struct`, ... |
| Identifier | `cout`, `total`, `_count` |
| Number | `42`, `3.14` (rejects malformed numbers like `1.2.3`) |
| String literal | `"hello"`, with `\"` escapes; unterminated strings are flagged `INVALID` |
| Char literal | `'a'`, `'\n'` |
| Operator | `+ - * / % = == != < > <= >= && \|\| ++ -- += -= *= /= ->` |
| Punctuator | `( ) { } [ ] ; ,` |

Comments (`// ...` and `/* ... */`) are recognized and skipped.

## Build

```bash
make
```

## Run

```bash
./lexical_analyzer [input_file] [output_file]
```

Both arguments are optional — with no arguments it reads `input.txt` and
writes `output.txt` in the current directory.

### Example

Input (`input.txt`):
```
cout << "hi" << endl; int a; float b; cout << "Helloworld" << endl;
```

Output (`output.txt`):
```
LEXEME                  TOKEN             LINE:COL
--------------------------------------------------
cout                    IDENTIFIER        1:1
<                       OPERATOR          1:6
<                       OPERATOR          1:7
"hi"                    STRING LITERAL    1:9
...
```

More examples, including comments and multi-character operators, are in
`tests/`.

## Project layout

```
include/Lexer.h     Token types and the Lexer class interface
src/Lexer.cpp        Tokenizer implementation
src/main.cpp         Reads a file, runs the lexer, writes the token table
tests/               Sample inputs exercising comments, operators, strings
docs/                Screenshot from the original 2023 version
```

## Possible future improvements

This started as a university semester assignment and has since been
rewritten with a cleaner token model, multi-character operators, comments,
and string/char literal support. Beyond that, worthwhile next steps would
be:

- **Symbol table with scoping** — track declared identifiers and their
  declared type/scope, and flag re-declarations or undeclared uses.
- **Numeric literal edge cases** — hex (`0x1F`), octal, and scientific
  notation (`1e-3`).
- **A parser on top of the token stream** — turn this into the front end of
  a small recursive-descent parser that builds an AST.
- **Better diagnostics** — instead of a bare `INVALID` token, report a
  proper error message with the line/column and a description of what
  went wrong (already have the position data, just need to surface it).
- **Automated tests** — a small test runner (or a framework like Catch2)
  that asserts on token output for each file in `tests/`, rather than
  eyeballing it.
- **CI** — a GitHub Actions workflow that builds and runs the test inputs
  on every push.

## Author

Javeria Batool
