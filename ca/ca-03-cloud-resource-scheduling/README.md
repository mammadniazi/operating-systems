# CA 03 - Cloud Resource Management and Heterogeneous Core Scheduling

Operating Systems - University of Tehran

This computer assignment explores two operating-systems topics:

1. **Shared-resource synchronization:** race conditions on shared revenue, mutex protection, deadlock demonstration, and deadlock prevention using resource ordering.
2. **Heterogeneous CPU scheduling:** an MLFQ-based simulator for a processor with one Performance core (P-Core) and two Efficiency cores (E-Cores), including queue aging, demotion, preemption, and energy accounting.

## Repository layout

```text
ca-03-cloud-resource-scheduling/
├── README.md
├── Makefile
├── .gitignore
├── docs/
│   └── OS-CA3-Assignment.pdf
├── report/
│   └── OS-CA3-Report.pdf
└── src/
    ├── phase1/
    │   ├── race_condition.c
    │   ├── mutex.c
    │   ├── deadlock.c
    │   └── deadlock_fix.c
    └── scheduler/
        ├── mlfq_scheduler.cpp
        └── mlfq_smp.cpp
```

## Build requirements

- Linux or WSL with GCC/G++ and GNU Make
- POSIX threads (`pthread`), available on standard Linux toolchains

Build all examples:

```bash
make
```

The executables are created under `bin/`.

Build only Phase 1 examples:

```bash
make phase1
```

Build only scheduler simulators:

```bash
make scheduler
```

Remove generated binaries:

```bash
make clean
```

## Run examples

```bash
./bin/race_condition
./bin/mutex
./bin/deadlock_fix
./bin/mlfq_scheduler
./bin/mlfq_smp
```

**Warning:** `./bin/deadlock` is an intentional deadlock demonstration. It may block indefinitely by design. Run it only when you are prepared to stop it manually (for example, with `Ctrl+C`). Use `deadlock_fix` to see the resource-ordering solution complete.

## Implementation notes

- The C synchronization examples are kept as separate programs so the unsynchronized, mutex-protected, deadlocking, and resource-ordered cases can be compared independently.
- `mlfq_smp.cpp` is the three-core simulator (one P-Core and two E-Cores) and includes the three hard-coded scenarios from the assignment.
- `mlfq_scheduler.cpp` is an additional earlier two-core scheduler example included in the submitted archive; it is not a replacement for the three-core `mlfq_smp.cpp` simulator.
- The source files from the submitted archive are preserved without changing their implementation. The supplied report and assignment PDF are included separately.

## Review before final submission

The assignment asks the scheduler to print an execution Gantt chart, per-process waiting/turnaround/response statistics, averages, CPU utilization, and total energy. The included `mlfq_smp.cpp` currently prints per-process statistics and energy totals, but its current output does **not** include the requested Gantt chart, averages, or CPU-utilization percentage. Review and complete these items before treating the scheduler as fully compliant with the assignment.

The report is included as received. Its discussion of the scheduling implementation and results should be checked against the final code and the assignment requirements before submission.
