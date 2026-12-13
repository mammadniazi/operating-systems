# Operating Systems Lab 04 — Synchronization in xv6

This repository contains the fourth Operating Systems laboratory project for the University of Tehran course (Spring 1405).

## Project Overview

The project explores synchronization mechanisms in the xv6 operating-system kernel and the effects of concurrent access to shared data.

## Main Topics

1. **Single-core and multi-core synchronization** — system-call counters, race conditions, spinlocks, and per-CPU counters.
2. **Producer–Consumer** — a bounded kernel buffer, spinlock-based protection, and blocking with `sleep` / `wakeup`.
3. **Readers–Writers Lock** — shared reader access, exclusive writer access, and writer-priority behavior to prevent writer starvation.
4. **Ticket Lock** — FIFO ordering and fairness when entering a critical section.

## Repository Structure

```text
lab-04-synchronization/
├── README.md
├── docs/
│   ├── OS-Lab4-Assignment.pdf
│   └── OS-Lab4-Theory-Answers.pdf
├── report/
│   └── OS-Lab4-Report.pdf
└── xv6-public/
    ├── Makefile
    ├── kernel source files
    └── user-level test programs
```

## Contents

- `xv6-public/`: xv6 source code and the group's implementation and test programs.
- `docs/OS-Lab4-Assignment.pdf`: the original laboratory assignment.
- `docs/OS-Lab4-Theory-Answers.pdf`: the group's answers to the theoretical questions.
- `report/OS-Lab4-Report.pdf`: the group's project report.

## Notes

This repository is an academic project archive. The implementation and results should be reviewed alongside the report and assignment specification.
