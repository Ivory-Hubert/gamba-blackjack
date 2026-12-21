SHELL = /usr/bin/env bash

.PHONY: clean strip plain graphics release
CC        = gcc
CCFLAGS   = -std=c99 -Wall -Wextra -pedantic -Werror -flto -O2 -MMD -MP
GUICFLAGS = -Wall -Wextra -pedantic -O2 -MMD -MP
GUILIBS   = -lraylib -lGL -lm -lX11
OUT       = $(HOME)/.local/bin/gamba

SRC  		= src/terminal.c src/engine.c
GUI_SRC		= src/graphics.c src/engine.c
RELEASE_OBJ = $(SRC:src/%.c=build/release/%.o)
PLAIN_OBJ   = $(SRC:src/%.c=build/plain/%.o)
GUI_OBJ		= $(GUI_SRC:src/%.c=build/gui/%.o)
DEPS 		= $(RELEASE_OBJ:.o=.d) $(PLAIN_OBJ:.o=.d) $(GUI_OBJ:.o=.d)

release: $(RELEASE_OBJ)
	$(CC) $(CCFLAGS) -o $(OUT) $(RELEASE_OBJ)

plain: $(PLAIN_OBJ)
	$(CC) $(CCFLAGS) -DPLAIN_MODE -o $(OUT) $(PLAIN_OBJ)

graphics: $(GUI_OBJ)
	$(CC) -o gamba $(GUI_OBJ) $(GUILIBS)

build/release/%.o: src/%.c | build/release
	$(CC) $(CCFLAGS) -c $< -o $@

build/plain/%.o: src/%.c | build/plain
	$(CC) $(CCFLAGS) -DPLAIN_MODE -c $< -o $@

build/gui/%.o: src/%.c | build/gui
	$(CC) $(GUICFLAGS) -c $< -o $@

build/release build/plain build/gui:
	mkdir -p $@

clean:
	rm -rf build

-include $(DEPS)
	
strip:
	strip $(OUT)
