CC      ?= cc
CFLAGS  ?= -std=c11 -Wall -Wextra -Wpedantic -O2
TARGET   = cscan
SRC      = src/main.c src/scanner.c

all: $(TARGET)

$(TARGET): $(SRC) include/scanner.h
	$(CC) $(CFLAGS) -o $@ $(SRC)

test: $(TARGET)
	sh tests/run.sh

clean:
	rm -f $(TARGET)

.PHONY: all test clean
