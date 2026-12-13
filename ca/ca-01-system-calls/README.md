# CA 01 - System Calls: Ghost Chat

Operating Systems - Spring 1405
University of Tehran

## Overview

This computer assignment implements a two-user terminal chat application in C on Linux. It demonstrates low-level system calls, process management, signals, and inter-process communication through System V message queues.

The submitted implementation includes:

- Initial session discovery through the hidden `.ghost_session` file.
- A shared System V message queue for communication between two local processes.
- Full-duplex messaging using `fork()` with separate sending and receiving processes.
- Self-destructing messages using the `BURN <seconds> <message>` command.
- Session cleanup and coordinated termination using `EXIT`, signals, `wait()`, `unlink()`, and `msgctl()`.

## Repository layout

```text
ca-01-system-calls/
|-- README.md
|-- Makefile
|-- .gitignore
|-- docs/
|   `-- OS-CA1-Assignment.pdf
|-- report/
|   `-- OS-CA1-Report.pdf
`-- src/
    `-- ghost.c
```

## Requirements

- Linux
- GCC
- System V message queue support

The two chat instances must run on the same Linux machine and from the same working directory, because the implementation uses a local session file and a local System V message queue.

## Build

From this directory, run:

```bash
make
```

Or compile directly:

```bash
gcc -std=c11 -Wall -Wextra -D_DEFAULT_SOURCE -O2 src/ghost.c -o ghost_chat
```

The source was compile-checked with the command above. Interactive behavior should be tested by running two instances in separate terminals.

## Run

Open two terminal windows, change both to this directory, and run:

```bash
./ghost_chat
```

Start the first instance and wait for the second instance to join. Then send messages from either terminal.

Special commands:

- `BURN <seconds> <message>`: send a message that is removed from the displayed chat history after the specified number of seconds.
- `EXIT`: leave the chat and trigger session cleanup.

## Files

- `docs/OS-CA1-Assignment.pdf`: original assignment specification.
- `report/OS-CA1-Report.pdf`: submitted project report supplied in the source archive.
- `src/ghost.c`: submitted C implementation, preserved as provided.

