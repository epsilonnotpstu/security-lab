# security-lab

Small, hands-on C labs for learning memory-safety vulnerabilities and the defenses that mitigate them.

![Language: C](https://img.shields.io/badge/Language-C-A8B9CC?logo=c&logoColor=white)
![Compiler: GCC](https://img.shields.io/badge/Compiler-GCC-blue)
![Platform: Linux x86--64](https://img.shields.io/badge/Platform-Linux%20x86--64-lightgrey)
![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)

> ⚠️ **Educational use only.** These labs are for learning and defensive security. Run them only on your own machine.

## Overview

The repository currently contains one lab, **Buffer Overflow**. It shows a basic stack-based buffer overflow in C and how compiler-level protections (stack canaries, ASLR) change the program's behavior.

| Lab | Directory | Topics |
|---|---|---|
| Buffer Overflow | [`buffer-overflow/`](buffer-overflow/) | `strcpy()` overflow, GCC compile-time warnings, `-fno-stack-protector` vs. stack protector, ASLR |

## Buffer Overflow Lab

### Objective

The goal of this lab is to understand:

- What a stack-based buffer overflow is
- How `strcpy()` can cause a buffer overflow
- How GCC detects the problem during compilation
- What happens when stack protection is disabled
- How stack protection detects and stops the overflow
- How ASLR randomizes stack addresses between runs

### Vulnerable Code

The vulnerability is caused by copying a string larger than the destination buffer:

```c
char name[5];
strcpy(name, "Rakib Hossain");   // 14 bytes (including '\0') into a 5-byte buffer
```

### Files

| File | Description |
|---|---|
| `vuln.c` | Vulnerable program: `greet()` copies a 14-byte string into `char name[5]` |
| `aslr_demo.c` | Prints the stack address of a local buffer, so you can compare addresses across runs |
| `vuln`, `vuln_protected`, `aslr_demo`, `output/` | Precompiled Linux x86-64 binaries committed with the lab |

### Build

Prerequisites: Linux (x86-64) and GCC. `gdb` is optional for debugging.

```bash
cd buffer-overflow

# Without stack protection (and without PIE)
gcc -fno-stack-protector -no-pie vuln.c -o vuln

# With stack protection (stack canary)
gcc -fstack-protector-strong vuln.c -o vuln_protected

# ASLR demo
gcc aslr_demo.c -o aslr_demo
```

At compile time, GCC already detects the overflow and warns:

```text
warning: '__builtin_memcpy' writing 14 bytes into a region of size 5 overflows the destination [-Wstringop-overflow=]
```

### Run and Observe

```bash
./vuln              # no canary: the overwritten stack frame typically crashes with a segmentation fault
./vuln_protected    # canary: glibc aborts with "*** stack smashing detected ***: terminated"

./aslr_demo         # run several times: the address of name[] changes on each run while ASLR is enabled
./aslr_demo
```

The exact crash behavior of `./vuln` depends on the compiler version and the stack layout. If the program reaches the line `After greet() - if you see this, return address was safe`, the overflow did not corrupt the return address on that build.

## Project Structure

```text
security-lab/
├── buffer-overflow/
│   ├── vuln.c            # vulnerable strcpy() example
│   ├── aslr_demo.c       # ASLR address demo
│   ├── vuln              # prebuilt, no stack protector
│   ├── vuln_protected    # prebuilt, with stack protector
│   ├── aslr_demo         # prebuilt
│   └── output/           # additional prebuilt binaries (with debug info)
└── .vscode/              # VS Code C/C++ and debugger settings
```

## Contributing

Suggestions and new lab ideas are welcome. Please open an issue first. Keep every lab self-contained and educational.

## License

This project is licensed under the [MIT License](LICENSE).

## Author

**Md. Afridi Alom Pranto** — Patuakhali Science and Technology University (PSTU), Bangladesh
GitHub: [@epsilonnotpstu](https://github.com/epsilonnotpstu)
