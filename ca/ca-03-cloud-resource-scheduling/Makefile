CC      := gcc
CXX     := g++
CFLAGS  := -Wall -Wextra -O2 -std=gnu11 -pthread
CXXFLAGS:= -Wall -Wextra -O2 -std=c++17
BIN     := bin

.PHONY: all clean phase1 scheduler

all: phase1 scheduler

phase1: $(BIN)/race_condition $(BIN)/mutex $(BIN)/deadlock $(BIN)/deadlock_fix

scheduler: $(BIN)/mlfq_scheduler $(BIN)/mlfq_smp

$(BIN):
	mkdir -p $(BIN)

$(BIN)/race_condition: src/phase1/race_condition.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@

$(BIN)/mutex: src/phase1/mutex.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@

$(BIN)/deadlock: src/phase1/deadlock.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@

$(BIN)/deadlock_fix: src/phase1/deadlock_fix.c | $(BIN)
	$(CC) $(CFLAGS) $< -o $@

$(BIN)/mlfq_scheduler: src/scheduler/mlfq_scheduler.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN)/mlfq_smp: src/scheduler/mlfq_smp.cpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf $(BIN)
