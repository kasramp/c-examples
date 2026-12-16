CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined -Isrc -I../unity/src
SRC = $(filter-out src/main.c,$(wildcard src/*.c))
TESTS = $(patsubst test/%.c,build/%,$(wildcard test/Test*.c))

.PHONY: test clean run asm
test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

build/Test%: test/Test%.c $(SRC) ../unity/src/unity.c | build
	$(CC) $(CFLAGS) $^ -o $@

build/demo: src/main.c $(SRC) | build
	$(CC) $(CFLAGS) $^ -o $@

run: build/demo
	./build/demo

asm: | build
	$(CC) -std=gnu11 -O3 -ffast-math -march=x86-64-v3 -S src/dot.c -o build/dot_v3.s

build:
	mkdir -p build

clean:
	rm -rf build
