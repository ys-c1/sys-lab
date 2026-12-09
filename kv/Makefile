CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -std=c11 -pthread
CPPFLAGS ?= -I.. -I.
SRC := $(wildcard src/*.c) ../wal/src/wal.c

all: test

test: build/test
	./build/test

build/test: $(SRC) test.c ../common.h
	@mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) test.c -o $@

tools: build/cli
	@echo "tools ready"

build/cli: $(SRC) cli.c ../common.h
	@mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) cli.c -o $@

clean:
	rm -rf build

.PHONY: all test tools clean
