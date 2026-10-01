CC = gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
TARGET = TwoSum_HashTable.exe
SOURCE = TwoSum_HashTable.c

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGET)