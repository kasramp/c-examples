CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined -Isrc -I../unity/src
SRC = $(filter-out src/main.c,$(wildcard src/*.c))
TESTS = $(patsubst test/%.c,build/%,$(wildcard test/Test*.c))

.PHONY: test clean run oob
test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

build/Test%: test/Test%.c $(SRC) ../unity/src/unity.c | build
	$(CC) $(CFLAGS) $^ -o $@

build:
	mkdir -p build

clean:
	rm -rf build

build/demo: src/main.c src/intbuf.c | build
	$(CC) $(CFLAGS) $^ -o $@

run: build/demo
	./build/demo

oob: build/demo
	./build/demo oob
