# TopProgrammingQs

A small C programming practice repository focused on classic interview-style problems and low-level string operations.

## What’s inside

### Strings
This section covers custom implementations of common C string functions:

- `mystrlen` — calculates the length of a string
- `mystrcpy` — copies one string into another
- `mystrncpy` — copies a fixed number of characters and handles padding behavior

Each folder contains a small C source file, a Makefile, and a short explanation to help understand the implementation and edge cases.

### Two Sum
This section includes C solutions for the classic Two Sum problem:

- a basic brute-force approach
- a hash-table based approach
- a written explanation of the interview reasoning and trade-offs

## How to run

From any folder with a `Makefile`:

```bash
make
./<program-name>
```

Examples:

```bash
cd Strings/mystrlen
make
./mystrlen
```

```bash
cd TwoSum
make
./TwoSum_HashTable.exe
```

## Purpose

This repo is meant for learning and interview prep, especially for:

- C memory and pointer behavior
- string manipulation fundamentals
- algorithmic problem solving
- understanding time and space complexity

## License

This project is provided under the MIT license. See the LICENSE file for details.
