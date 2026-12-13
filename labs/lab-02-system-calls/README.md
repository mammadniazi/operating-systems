# Lab 02 - System Calls in xv6

Operating Systems Laboratory course project, University of Tehran.

This project extends the educational xv6 x86 operating system with system-call functionality and user-space test programs.

## Main topics

- Adding system calls to xv6 and connecting user-space wrappers to kernel handlers.
- Generating pseudo-random numbers with `setSeed` and `getRandomNumber`.
- Retrieving process information with `process_information`.
- Sorting integers in the kernel with `sort_numbers` and comparing it with a user-space sorting program.

## System calls

- `setSeed`
- `getRandomNumber`
- `process_information`
- `sort_numbers`

## User-space test programs

- `dice.c` - exercises the pseudo-random number system calls.
- `getpidtest.c` - a small process-ID test program.
- `test_proc.c` - exercises process information on a process tree.
- `sort_numbers.c` - exercises kernel-side sorting.
- `usort.c` - user-space sorting implementation for comparison.

## Repository layout

```text
lab-02-system-calls/
├── README.md
├── docs/
│   └── OS-Lab2-Assignment.pdf
├── report/
│   └── OS-Lab2-Report.pdf
└── xv6-public/
    ├── Makefile
    ├── syscall.c
    ├── syscall.h
    ├── sysproc.c
    ├── proc.c
    └── ...
```

## Build notes

The xv6 source tree includes its Makefile and `.gitignore`. Building and running it requires the compatible 32-bit x86 toolchain and QEMU expected by this xv6 version. The source has not been independently rebuilt as part of preparing this archive.

## Reference

The xv6 source is based on the MIT `xv6-public` teaching operating system. See the included `xv6-public/LICENSE` for license information.
