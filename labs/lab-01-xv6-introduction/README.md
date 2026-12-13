# Operating Systems Laboratory — Lab 01: Introduction to xv6

**Author:** Mohammad Niyazi  
**Institution:** University of Tehran  
**Course:** Operating Systems Laboratory

## Overview

This repository contains my implementation and report for the first Operating Systems Laboratory assignment, based on the educational **xv6-public (x86)** operating system from MIT.

The work includes changes to the xv6 startup message and the console input/editor behavior.

## Implemented features

- Display a custom startup message when xv6 boots.
- Move the console cursor left and right while editing the current input line.
- Navigate between words with `Ctrl+A` and `Ctrl+D`.
- Undo the most recently typed group of characters with `Ctrl+Z`.
- Select text with `Ctrl+S`, copy with `Ctrl+C`, paste with `Ctrl+V`, and delete or replace the selected text.

## Repository structure

```text
.
├── README.md
├── report/
│   └── Lab-01-Report.pdf
└── xv6-public/
    ├── Makefile
    ├── console.c
    ├── init.c
    ├── ... xv6 source files
    └── LICENSE
```

## Build and run

The xv6 source is in `xv6-public/`. On a compatible x86 Linux environment with the required 32-bit build tools and QEMU installed:

```bash
cd xv6-public
make
make qemu
```

For a terminal-only QEMU session, the upstream project also provides `make qemu-nox`.

## Upstream project and license

This work is based on [MIT's xv6-public](https://github.com/mit-pdos/xv6-public). The upstream license is retained in `xv6-public/LICENSE`.

## Note before making this repository public

The original source and report include student-identifying information. Keep this repository **Private** until that information has been removed or redacted from both `xv6-public/init.c` and `report/Lab-01-Report.pdf`.
