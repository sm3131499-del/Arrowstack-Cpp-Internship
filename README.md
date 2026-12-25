# Task 2: Fast Text Indexing & Regex Search Utility

## Project Description
A C++ command-line application that loads a text file and provides fast word searching and regular expression searching.

## Features
- Loads text files.
- Counts total lines.
- Counts unique words.
- Searches words using an indexed data structure.
- Supports Regex-based searching.
- Displays matching line numbers.
- Provides a simple menu-driven interface.

## Technologies Used
- C++
- STL (Standard Template Library)
- File Handling
- Regular Expressions (`regex`)

## How to Compile
```bash
g++ main.cpp -std=c++17 -o task2.exe
```

## How to Run
```bash
./task2.exe
```

## Testing
- Successfully loaded `sample.txt`.
- Total lines: 3.
- Unique words: 9.
- Word search tested with `text`.
- Regex search tested with `programming`.
- Both searches returned the expected results.

## Author
Ayush Mishra