CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -D_DEFAULT_SOURCE -O2
TARGET := ghost_chat
SOURCE := src/ghost.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET)
