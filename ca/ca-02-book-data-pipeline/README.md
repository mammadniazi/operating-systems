# CA 02 - Book Data Processing Pipeline

**Operating Systems - Spring 1405 | University of Tehran**

This assignment implements a multi-process pipeline that processes book prices and user ratings from CSV files and calculates one final score for each matching `book_id`.

## Pipeline overview

The program uses four independent processes:

- **Father (`main.cpp`)**: creates the pipes, starts the three stages with `fork()` and `exec()`, sends the input file names, receives final results, waits for the child processes, and removes the FIFOs.
- **Stage 1 (`include/stage1.cpp`)**: reads `Books.csv` line by line, calculates the mean price for each `book_id`, and sends each result to Stage 2 through a named pipe (FIFO).
- **Stage 3 (`include/stage3.cpp`)**: reads `Ratings.csv` line by line, calculates the mean rating for each `book_id`, and sends each result to Stage 2 through a named pipe (FIFO).
- **Stage 2 (`include/stage2.cpp`)**: combines the ordered streams by `book_id`, calculates `BookScore = MeanPrice / MeanRating`, and sends the result to Father through an unnamed pipe.

The assignment requires process-based communication using unnamed pipes and named pipes (FIFOs); threads are not used.

## Project structure

```text
ca-02-book-data-pipeline/
├── main.cpp
├── Makefile
├── Books.csv
├── Ratings.csv
├── include/
│   ├── stage1.cpp
│   ├── stage2.cpp
│   └── stage3.cpp
├── docs/
│   └── OS-CA2-Assignment.pdf
├── report/
│   └── OS-CA2-Report.pdf
├── examples/
│   └── sample-output.txt
├── .gitignore
└── README.md
```

## Requirements

- Linux
- `g++` with C++11 support
- `make`

## Build and run

Run these commands from this directory:

```bash
make
./main
```

The program expects `Books.csv` and `Ratings.csv` in the project root. The provided datasets are named accordingly because the source code opens these exact, case-sensitive file names.

To remove generated executables:

```bash
make clean
```

## Input data assumptions

- Both CSV files contain a header row.
- `Books.csv` has the columns `book_id,price`.
- `Ratings.csv` has the columns `book_id,rating`.
- Records are grouped and sorted by `book_id`, as assumed by the streaming aggregation and merge logic.

## Notes

- The executables (`main`, `stage1`, `stage2`, `stage3`) are build artifacts and are intentionally not included in this repository.
- The assignment statement and the submitted report are kept separately under `docs/` and `report/`.
