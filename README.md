# Buffer Overflow — Hands-on Security Lab

A small educational lab demonstrating a basic **stack-based buffer overflow** in C and showing how compiler-level stack protection changes the program's behavior.

> ⚠️ This project is for educational and defensive security learning only.

## Objective

The goal of this lab is to understand:

- What a stack-based buffer overflow is
- How `strcpy()` can cause a buffer overflow
- How GCC detects the problem during compilation
- What happens when stack protection is disabled
- How stack protection detects and stops the overflow

## Vulnerable Code

The vulnerability is caused by copying a string larger than the destination buffer:

```c
char name[5];
strcpy(name, "Rakib Hossain");
