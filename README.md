# Classical Ciphers Toolkit (C++)

A console program for a computer security course project. It implements two classical encryption methods and a letter-frequency analyzer.

## Features
- **Playfair Cipher**: encrypt and decrypt text using a keyword
- **Affine Cipher**: encrypt and decrypt text using keys A and B
- **Letter Frequency Analysis**: counts the letters A, E, I, O, T in a paragraph and shows each one's percentage of the total

## Technologies
- C++
- Strings and character arrays
- Modular arithmetic (mod 26)
- 5x5 key table (Playfair)

## How to Run
1. Install a C++ compiler (such as g++).
2. Compile:
   ```
   g++ main.cpp -o ciphers
   ```
3. Run:
   ```
   ./ciphers
   ```
   On Windows: `ciphers.exe`

## Usage Notes
- Playfair: enter the text and key as a single word (no spaces).
- Affine: use capital letters. Key A must be coprime with 26 (for example 1, 3, 5, 7, 9, 11, 15, 17, 19, 21, 23, 25).

## What I Learned
- How classical ciphers work
- Modular arithmetic and modular inverses
- Working with 2D arrays and strings in C++
