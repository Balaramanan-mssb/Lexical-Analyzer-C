# Lexical-Analyzer-C
A C-based Lexical Analyzer that performs token detection and validation of C source programs by identifying keywords,

identifiers, operators, literals, constants, comments, and syntax errors.

The project reads a C program as input, analyzes each character, groups them into tokens, and classifies them into keywords,

identifiers, operators, constants, symbols, literals, and comments.

Project Overview:

A compiler performs lexical analysis as the first phase of compilation. The lexical analyzer converts the source code into 

a sequence of tokens and detects invalid patterns.

This project demonstrates the implementation of a simple C lexer using:

- File handling
  
- String manipulation
  
- Character processing
  
- Pattern matching
  
- Token validation logic

Features:

Token Identification

The analyzer identifies Keywords, Identifiers, Operators, Special symbols, Numeric constants, String literals

Character literals, Comments and Preprocessor directives.


Keyword Detection

Supports standard C keywords such as int, float, double, char, if, else, for, while, return, struct, typedef

static, const and sizeof.

