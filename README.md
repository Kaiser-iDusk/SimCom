# SimCom Compiler & Interpreter

SimCom is a custom programming language designed with an intuitive syntax and hierarchical scoping. SimCom source files use the `.sp` file extension.

## Language Features (`.sp`)

SimCom boasts a robust feature set mapping basic and intermediate imperative concepts:
- **Global Function Definitions:** Strongly-typed function declarations with zero or more arguments, structured as `f(<return_type>): <name>(<args>) -> ... end`. (e.g. `f(int): main() -> ... end`).
- **Data Types:** Natively supports integer structures (`int`) and `void` returns.
- **Variable Assignments:** Scoped variable declarations (`int i = 0`) and re-assignments (`i = 1`) properly tracked through local and parent mapping networks.
- **Control Flow (Conditionals):** Dynamic branches supporting `if`, `elif`, and `else` scopes.
- **Iteration (For Loops):** Custom step-based loops matching the sequence `for <iter>=<start>:<step>:<end> -> ... end`.
- **Print Statements:** Built-in `print(<expr>)` logic evaluates inner expressions and variables directly into standard output.
- **Robust Arithmetic & Booleans:** Natively parsed operational precedence supporting standard math (`+`, `-`, `*`, `/`) and discrete comparators (`==`, `!=`, `<`, `>`, `<=`, `>=`).
- **Function Invocation & Recursion:** Global scoping permits recursive functionality and strict cross-function evaluation.

## Compiler & Execution Pipeline

The toolchain executes under a meticulously developed, strictly ordered four-layer structure:

1. **Lexer:** Operates raw string tokenization, translating syntax symbols into categorizable program semantics.
2. **Parser:** Builds a dynamic Abstract Syntax Tree (AST), tracking functions, tracking order-of-operation expression relationships, defining nested structural scopes, and enforcing grammatical syntax sequences.
3. **Semantic Analyzer:** Executes pre-runtime validation: checking operand mismatches, resolving referencing links statically, rejecting nested variable re-declarations, handling semantic scope analysis via Environment hierarchies, and guarding function call footprints through the strict pre-defined `FunctionRegistry`.
4. **Interpreter:** An isolated active runtime engine executing the mapped AST nodes linearly. It creates localized dynamic memory stack instances (`RunTimeEnv`), respects dynamic scoping modifications, handles return bubbling through exceptions flawlessly, and evaluates outputs safely.

---

### Development Adherence
When contributing to SimCom's core toolchain, please ensure:
1. Always name runtime configurations and generated executable binaries with strict version iteration markers without underscores (e.g. `parserv6`, `interpreterv5`).
2. Always keep explicit tester entrypoints structured universally as `{file-name}_tester.cpp` (e.g. `lex_tester.cpp`, `parse_tester.cpp`, `interpret_tester.cpp`).
3. Always implement `snake_case` nomenclature for all additional source files.
