# Custom C++ Interpreter & REPL 

A lightweight, fully functional interpreter for a custom mathematical programming language built from scratch in C++. This project demonstrates a deep understanding of compiler theory, lexical analysis, and syntax parsing without relying on any external parsing libraries (like Bison or Yacc).

## Core Architecture
* **Lexer:** Reads raw string input and tokenizes it (identifies numbers, operators, parentheses, and variable identifiers).
* **Parser:** Implements a **Recursive Descent Parsing** algorithm. It correctly handles mathematical operator precedence (e.g., multiplication before addition) and deeply nested parentheses.
* **Evaluator & Memory:** Features a stateful runtime environment using `std::unordered_map` to store, retrieve, and reassign global variables.
* **REPL Console:** Includes an interactive Read-Eval-Print Loop interface for real-time code execution.

## Supported Features
* Basic arithmetic operations: `+`, `-`, `*`, `/`
* Correct operator precedence and nested grouping: `( )`
* Variable assignment and memory retrieval: `x = 10`

## Tech Stack
* **Language:** C++11 (or higher)
* **Standard Library:** `<iostream>`, `<string>`, `<cctype>`, `<unordered_map>`

## How to Build and Run

1. **Compile the code** using any standard C++ compiler (e.g., `g++`):
   ```bash
   g++ interpreter.cpp -o interpreter.exe

2. Launch the REPL environment:
   .\interpreter.exe


   Example REPL Session
   --- MyLanguage Console ---
Type 'exit' to quit.

>> x = 15
>> y = 2
>> result = x * y + (10 / 2)
>> result
35
>> exit