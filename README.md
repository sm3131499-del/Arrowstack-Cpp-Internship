# Task 1: Custom Generic Standard Template Library

A C++17 project implementing three generic data structures using templates, without std::vector or std::map.

## Features

- CustomVector: dynamic array, automatic capacity growth, indexed access and bounds checking.
- CustomMap: key-value storage, lookup and updating existing keys.
- CustomTree: binary search tree with insertion, search and inorder traversal.

## Requirements

- C++17 compiler (g++)

## Compile and Run

g++ main.cpp -std=c++17 -o task1.exe

On Windows PowerShell:

.\task1.exe

## Expected Output

Vector: 10 20 30
Map: Aman
Updated Map: Shashank
Tree inorder: 30 50 70
Search 30: Found

## Complexity

- Vector append: amortized O(1)
- Vector indexed access: O(1)
- Map lookup and update: O(n)
- Tree insertion and search: O(h), where h is the tree height.

## Limitations

The map uses linear search. The binary search tree is not self-balancing. These are educational implementations, not full replacements for the C++ standard library.

## Validation

Compiled with C++17 and manually verified vector growth, map lookup and update, tree traversal and search using the sample program.