config ?= debug

FOLDER := day2

CC := clang
CFLAGS := -Wall -Wextra -std=c11
DEBUG_FLAGS := -DDEBUG -g
RELEASE_FLAGS := -DNDEBUG -O3
IFLAGS := -I./include
EXECUTABLE := main.bin

ifeq ($(OS),Windows_NT)
	EXECUTABLE = main.exe
else
	CFLAGS += -lm
	DEBUG_FLAGS += -fsanitize=address
endif

ifeq ($(config), debug)
	CFLAGS += $(DEBUG_FLAGS)
else
	CFLAGS += $(RELEASE_FLAGS)
endif

all: build run

run:
	./build/$(EXECUTABLE)

.PHONY: build
build:
	@-mkdir build
	$(CC) $(FOLDER)/main.c -o build/$(EXECUTABLE) $(IFLAGS) $(CFLAGS)

