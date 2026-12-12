# Runs every example's tests: each directory with its own Makefile is one example.
EXAMPLES = $(patsubst %/Makefile,%,$(wildcard */Makefile))

.PHONY: test clean
test:
	@for d in $(EXAMPLES); do echo "== $$d"; $(MAKE) -C $$d test || exit 1; done

clean:
	@for d in $(EXAMPLES); do $(MAKE) -C $$d clean; done
