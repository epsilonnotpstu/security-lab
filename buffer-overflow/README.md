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
```

`"Rakib Hossain"` needs 14 bytes (13 characters plus the terminating `'\0'`), but `name` has only 5. The extra 9 bytes overwrite neighbouring stack memory, such as the saved frame pointer and part of the return address.

## Files

| File | Description |
|---|---|
| `vuln.c` | Vulnerable program (`greet()` overflows `name[5]`) |
| `aslr_demo.c` | Prints the address of a stack buffer to show ASLR |
| `vuln` | Prebuilt without a stack protector (non-PIE) |
| `vuln_protected` | Prebuilt with a stack protector |
| `aslr_demo` | Prebuilt ASLR demo |
| `output/` | Additional prebuilt binaries with debug info |

## Steps

### 1. Compile and observe the GCC warning

```bash
gcc -Wall vuln.c -o vuln_default
```

GCC detects the overflow at compile time:

```text
warning: '__builtin_memcpy' writing 14 bytes into a region of size 5 overflows the destination [-Wstringop-overflow=]
```

### 2. Disable stack protection

```bash
gcc -fno-stack-protector -no-pie vuln.c -o vuln
./vuln
```

Without a stack canary, nothing checks the stack frame before `greet()` returns. The corrupted frame typically causes a **segmentation fault**.

### 3. Enable stack protection

```bash
gcc -fstack-protector-strong vuln.c -o vuln_protected
./vuln_protected
```

The canary value placed before the saved registers is overwritten. glibc detects this when the function returns and aborts the program:

```text
*** stack smashing detected ***: terminated
```

### 4. ASLR

```bash
gcc aslr_demo.c -o aslr_demo
./aslr_demo
./aslr_demo
```

With ASLR enabled, the printed address of `name[]` changes on every run.

## Takeaways

- Never use unbounded copies such as `strcpy()` on fixed-size buffers. Prefer bounded alternatives (`snprintf`, `strncpy` with explicit termination, or `strlcpy` where available) and check the input length.
- Keep compiler warnings enabled (`-Wall`) and treat overflow warnings as bugs.
- Stack canaries, ASLR and non-executable stacks are mitigations. They do not replace correct bounds checking.
