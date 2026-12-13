CC = g++
CFLAGS = -Wall -std=c++11

all: main stage1 stage2 stage3

main: main.cpp
	$(CC) $(CFLAGS) main.cpp -o main

stage1: include/stage1.cpp
	$(CC) $(CFLAGS) include/stage1.cpp -o stage1

stage2: include/stage2.cpp
	$(CC) $(CFLAGS) include/stage2.cpp -o stage2

stage3: include/stage3.cpp
	$(CC) $(CFLAGS) include/stage3.cpp -o stage3

clean:
	rm -f main stage1 stage2 stage3
