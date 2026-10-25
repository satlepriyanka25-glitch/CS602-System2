This project implements a Two-Pass Assembler for 32-bit x86 (IA-32) assembly language.
It parses assembly instructions, handles labels, registers, ModR/M, SIB, immediate and displacement values.
The assembler performs Pass 1 for symbol/address calculation and Pass 2 for generating machine code.
The final machine code is generated in Little-Endian format.


Mrunalini Mahendra Padir 25111039

This file prepares assembly code before the main processing.
It removes comments and labels, separates the mnemonic and operands, and converts them to uppercase.
The processed line is then ready for further assembly and machine-code generation.


Anushka Sudhir Joshi 25111027

This program is used to validate assembly language mnemonics and check the expected number of operands for each instruction.

Ashish Kailas Shekade 25111051

This project can be used as a basic component of an assembler or assembly-language instruction validator to ensure that only supported 32-bit registers are used.


Priyanka Kalyan Satle (25111049)

This program is to check a sample 32-bit x86 (IA-32)assembly program using a opcode file.
This program takes two input files,one for the opcode(.txt) and second for the assembly program (.asm).It checks whether the mnemonic is  is present in the opcode file and checks the number of operands.
If the mnemonic is not found pr the number of operands is wrong ,it shows an error. 


Mrunalini Mahendra Padir 25111039

This file is used to preprocess the assembly code before further processing.
It removes comments and labels, separates the mnemonic and operands, and cleans the input format.
It also handles multiple operands properly so the instruction can be processed easily later.


Anushka Sudhir Joshi 25111027

This file is used to convert assembly data directives into the corresponding hexadecimal byte representation.


Ashish Kailas Shekade 25111051

This program performs subtraction of two integer values using x86 Assembly language.



Priyanka Kalyan Satle (25111049)

- Preprocessor Header File in C++
This file contains three functions used to clean and process assembly language instructions.This code prepares assembly instructions before checking them for errors.
-Functions
1. trim()
Removes extra spaces from the beginning and end of a string.
2. toUpper()
Converts lowercase letters into uppercase letters.
3. removeComment() 
Removes comments starting with a semicolon (`;`).



Mrunalini Mahendra Padir 25111039

This file contains C++ functions to trim spaces, convert decimal and hexadecimal numbers, split data values, identify data directive sizes (`DB`, `DW`, `DD`), and calculate the memory size required for data values.



Anushka Sudhir Joshi 25111027

This file creates and displays a Symbol Table from an assembly code :
createSymbolTable() reads the assembly file and stores symbol details like name, size, value, address, section, and status.
displaySymbolTable() displays all symbol details in table format.
It handles variables, labels, global symbols, and external symbols.



Ashish Kailas Shekade 25111051

This program creates a symbol table from the "input.asm" file and displays it using functions defined in "symbolTable.h".


Anushka Sudhir Joshi 25111027

 In flagRegister.h four flags of the Intel EFLAGS register using C++.
 CF (Carry Flag): Checks carry or borrow in arithmetic operations.
 ZF (Zero Flag): Checks whether the result is zero.
 SF (Sign Flag): Checks the sign bit of the result.


Priyanka Kalyan Satle (25111049)

This file is the main part of the EFLAGS. It displays a menu with three options.
1. Display Symbol Table: Displays the symbols from input.asm.
2. Demonstrate EFLAGS:Shows flag calculations for the addition and subtraction.
3. Calculate Flags:Allows the user to enter numbers and calculate flags for the ADD and SUB operations.
-It uses symbolTable.h to display the symbol table and flagRegister.h to calculate and display the four flags: CF, ZF, SF, and OF.
 
 
 ed arithmetic overflow.
 It contains functions to calculate flags after addition (ADD) and subtraction (SUB). It also displays the flag values.
