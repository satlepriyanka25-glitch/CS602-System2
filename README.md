This project implements a Two-Pass Assembler for 32-bit x86 (IA-32) assembly language.
It parses assembly instructions, handles labels, registers, ModR/M, SIB, immediate and displacement values.
The assembler performs Pass 1 for symbol/address calculation and Pass 2 for generating machine code.
The final machine code is generated in Little-Endian format.


Mrunalini Maahendra Padir 25111039

This file preprocesses assembly code before encoding.
It removes comments, separates the mnemonic and operands, and converts them to uppercase.
It prepares each assembly line into a simple format for further processing.
