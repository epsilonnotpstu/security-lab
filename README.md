The name buffer has space for only 5 bytes, while the string requires 14 bytes including the null terminator.

Therefore, strcpy() writes beyond the boundary of the name buffer.

Environment
OS: Manjaro Linux
Compiler: GCC
Language: C
Architecture: x86_64
Compilation
1. Protection Disabled

The first version was compiled with stack protection disabled:

gcc -fno-stack-protector -no-pie -o vuln vuln.c

Run:

./vuln
Result

The program produced:

Before greet()
Enter name: Hello, Rakib Hossain
Segmentation fault (core dumped)

Exit code:

139

This demonstrates that the memory corruption can cause the program to crash when stack protection is disabled.

2. Protection Enabled

The same source code was compiled normally:

gcc -o vuln_protected vuln.c

Run:

./vuln_protected
Result

The program produced:

Before greet()
Enter name: Hello, Rakib Hossain
*** stack smashing detected ***: terminated

Exit code:

134

In this case, the compiler's stack protection detected the corrupted stack state and terminated the program.

Compiler Warning

GCC also detected the problem during compilation:

warning: ‘__builtin_memcpy’ writing 14 bytes into a region of size 5 overflows the destination

This confirms that the program attempts to write more data than the destination buffer can hold.

Comparison
Build	Stack Protection	Result
vuln	Disabled	Segmentation fault
vuln_protected	Enabled	Stack smashing detected
Key Learning

This experiment demonstrates an important security principle:

Writing beyond the boundary of a memory buffer can corrupt stack memory and lead to crashes or potentially more serious security vulnerabilities.

Modern compilers and operating systems provide several protections against memory corruption. Stack canaries are one such protection, allowing some forms of stack corruption to be detected before the program continues execution.
