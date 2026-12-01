CC      = gcc
CFLAGS  = -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined

build/%: %/main.c | build
	$(CC) $(CFLAGS) $< -o $@ -lm

build:
	mkdir -p build

run: build/day-$(DAY)
	cd day-$(DAY) && ../build/day-$(DAY) < input.txt

clean:
	rm -rf build

.PHONY: run clean