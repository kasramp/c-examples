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

BENCH_OPT = -O2
BENCH_CFLAGS = -std=c11 -Wall -Wextra -Werror -Isrc

.PHONY: bench
bench: | build
	$(CC) $(BENCH_CFLAGS) $(BENCH_OPT) -fno-builtin -fno-tree-loop-distribute-patterns -c src/my_string.c -o build/my_string.o
	$(CC) $(BENCH_CFLAGS) $(BENCH_OPT) -fno-builtin src/main.c build/my_string.o -o build/bench
	./build/bench
