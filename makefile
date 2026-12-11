config ?= debug

FOLDER := day1

CC := clang
CFLAGS := -Wall -Wextra -lm -std=c11
# DEBUG_FLAGS := -DDEBUG -g -fsanitize=address
DEBUG_FLAGS := -DDEBUG -g
RELEASE_FLAGS := -DNDEBUG -O3
IFLAGS := -I./include

ifeq ($(config), debug)
	CFLAGS += $(DEBUG_FLAGS)
else
	CFLAGS += $(RELEASE_FLAGS)
endif

.PHONY: build

all: build run

run:
	./build/main.bin

build:
	@-mkdir build
	$(CC) $(FOLDER)/main.c -o build/main.bin $(IFLAGS) $(CFLAGS)

