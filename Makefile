SHELL = /usr/bin/env bash

.PHONY: clean strip plain release
CC      = gcc
CCFLAGS = -std=c99 -Wall -Wextra -pedantic -Werror -O2 -MMD -MP
OUT     = ~/.local/bin/gamba

SRC  		= src/main.c
RELEASE_OBJ = $(SRC:src/%.c=build/release/%.o)
PLAIN_OBJ   = $(SRC:src/%.c=build/plain/%.o)
DEPS 		= $(RELEASE_OBJ:.o=.d) $(PLAIN_OBJ:.o=.d)

release: $(RELEASE_OBJ)
	$(CC) $(CCFLAGS) -o $(OUT) $(RELEASE_OBJ)

plain: $(PLAIN_OBJ)
	$(CC) $(CCFLAGS) -DPLAIN_MODE -o $(OUT) $(PLAIN_OBJ)

build/release/%.o: src/%.c | build/release
	$(CC) $(CCFLAGS) -c $< -o $@

build/plain/%.o: src/%.c | build/plain
	$(CC) $(CCFLAGS) -DPLAIN_MODE -c $< -o $@

build/release build/plain:
	mkdir -p $@

clean:
	rm -rf build

-include $(DEPS)
	
strip:
	strip $(OUT)
