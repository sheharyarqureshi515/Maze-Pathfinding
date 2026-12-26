CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2
PYTHON ?= python3
TARGET = maze_game
SOURCES = src/adt_queue.c src/adt_stack.c src/explore.c src/main.c src/maze.c
HEADERS = src/adt_queue.h src/adt_stack.h src/explore.h src/maze.h

ifeq ($(OS),Windows_NT)
    TARGET := $(TARGET).exe
endif

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) $(LDFLAGS) -o $@

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	$(PYTHON) -m unittest discover -s tests -v

clean:
	$(RM) $(TARGET)
