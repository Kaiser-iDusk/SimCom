This is a development guide for the SimCom compiler.
Following features have been added:

1. The Lexer can tokenize commonly used tokens like keywords, identifiers, special-symbols and system symbols.
2. The Parser can read and parse variable declarations, for loops and function declaration along with arguments passed.
3. The AST can be built without variable memory.

The following adherence is necessary for development:

1. Always name binaries with {bin-name}_v{xx}, for eg, lexer_v1 or parser_v2
2. Always keep the tester files as {file-name}_tester.cpp, for eg, lex_tester.cpp
3. Use snake case for file names.
