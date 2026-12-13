# Operating Systems Lab 03 — Scheduling in xv6

Course: Operating Systems Laboratory, University of Tehran  
Semester: Spring 1405

## Overview

This project studies process scheduling in the educational xv6 operating system and experiments with multiple scheduling policies. The assignment covers the existing Round Robin scheduler, a multi-level scheduling design, aging, and user-level test programs.

## Topics covered in the assignment and report

- Round Robin scheduling and timer-tick preemption
- Shortest-Job-First (SJF)-style selection using estimated burst time and confidence
- First-Come, First-Served (FCFS) scheduling
- Multi-Level Feedback Queue (MLFQ)
- Weighted Round Robin (WRR) time slicing between queues
- Aging to reduce starvation
- Kernel system calls for process initialization, queue changes, and process information:
  - `init_process(pid, burst_time, confidence)`
  - `change_queue(pid, queue_level)`
  - `print_info()`

## Repository layout

```text
lab-03-process-scheduling/
├── README.md
├── docs/
│   └── OS-Lab3-Assignment.pdf
├── report/
│   └── OS-Lab3-Report.pdf
└── xv6-public/
    ├── Makefile
    ├── proc.c
    ├── proc.h
    ├── trap.c
    ├── syscall.c
    ├── sysproc.c
    ├── syscall.h
    ├── user.h
    ├── usys.S
    └── ...
```

The `xv6-public` directory contains the submitted xv6 source tree, supporting scripts, test programs, and the captured test output (`test.txt`). Generated object files, disassembly files, disk images, compiled executables, and the nested `.git` directory have been omitted; they can be regenerated when building the project.

## Build and run

Build and run from the `xv6-public` directory in an environment with the compatible xv6 x86 toolchain and QEMU installed:

```sh
make
make qemu
```

The provided Makefile sets `CPUS` to `1` by default, as used for part of the scheduling experiments. The number of CPUs can be overridden when invoking `make` if required by the assignment.

## Implementation snapshot note

This archive preserves the submitted source as received; it does not silently modify or complete the implementation. In this snapshot, the active `scheduler()` in `proc.c` is still the original process-table scan, while several alternative scheduler implementations appear inside block comments. The demotion and queue time-slice handling in `trap.c` is also commented out. The report describes experiments and results for the scheduling policies, so compare the report with the active code before presenting this snapshot as a fully enabled implementation of every policy.

## Group

- Mohammad Niyazi
- Mani Mohseni
- Alireza Bahramvand

Keep this repository private unless you have permission to publish the assignment statement and group report. The report contains student-identifying information.
