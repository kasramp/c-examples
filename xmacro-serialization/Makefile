CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined -Isrc -I../unity/src
SRC = $(filter-out src/main.c,$(wildcard src/*.c))
TESTS = $(patsubst test/%.c,build/%,$(wildcard test/Test*.c))

.PHONY: test clean
test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

build/Test%: test/Test%.c $(SRC) ../unity/src/unity.c | build
	$(CC) $(CFLAGS) $^ -o $@

build:
	mkdir -p build

clean:
	rm -rf build

.PHONY: run
run: | build
	$(CC) $(CFLAGS) $(SRC) src/main.c -o build/demo
	./build/demo
