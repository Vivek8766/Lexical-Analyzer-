# Lexical Analyzer in C

## Overview

This project implements a basic Lexical Analyzer using the C programming language.

A Lexical Analyzer is the first phase of a compiler. It reads source code character by character and groups the characters into meaningful units called tokens.

This project analyzes a C source file and identifies different types of tokens.

## Features

- Keyword Recognition
- Identifier Recognition
- Integer Constant Recognition
- Floating-Point Constant Recognition
- String Literal Recognition
- Character Literal Recognition
- Operator Recognition
  - Single-character operators
  - Two-character operators
  - Three-character operators
- Special Symbol Recognition
- Invalid Symbol Detection
- Preprocessor Directive Recognition
- File Handling using `fopen()` and `fgetc()`

## Project Structure

```text
Lexical-Analyzer-in-C/
│
├── main.c       # Main function and file handling
├── lexical.c    # Lexical analyzer implementation
├── lexical.h    # Function declaration
├── input.c      # Sample C source code
└── README.md    # Project documentation
```

## Technologies Used

- Programming Language: C
- Compiler: GCC
- Concepts:
  - File Handling
  - String Handling
  - Character Handling
  - Conditional Statements
  - Loops
  - Functions
  - Arrays

## How to Compile

Make sure GCC is installed.

Open the terminal in the project directory and execute:

```bash
gcc main.c lexical.c -o lexer
```

## How to Run

```bash
./lexer
```

The program reads the source code from `input.c` and displays the identified tokens.

## Sample Input

```c
#include<stdio.h>

int main()
{
    int a = 10;
    float b = 3.14;
    char c = 'x';

    char str[] = "Hello World!!";

    if(a > 5)
    {
        printf("a is greater than 5");
    }

    for(int i = 0; i < a; i++)
    {
        printf("%d", a);
    }

    printf("\n");

    return 0;
}
```

## Expected Token Categories

The analyzer identifies tokens such as:

- PREPROCESSOR DIRECTIVE
- KEYWORD
- IDENTIFIER
- INTEGER CONSTANT
- FLOAT CONSTANT
- STRING LITERAL
- CHARACTER LITERAL
- OPERATOR
- SPECIAL SYMBOL
- INVALID SYMBOL

## Learning Outcomes

Through this project, I gained practical experience in:

- Understanding the basics of lexical analysis.
- Reading source code character by character.
- Identifying and classifying different tokens.
- Working with C strings and character functions.
- Implementing file handling in C.
- Understanding how lexical analysis contributes to compiler design.

## Future Improvements

- Support for single-line and multi-line comments.
- Improved validation of numeric and character literals.
- Recognition of additional C language tokens.
- Better error reporting.

## Author

**Vivek Ramesh Bhalerao**

Electronics and Telecommunication Engineering Graduate

Interested in Embedded Systems, C Programming, and Software Development.
