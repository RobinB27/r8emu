CC = gcc
CFLAGS = -Wall -Wextra -I./lib

ifeq ($(DEBUG),1)
CFLAGS += -DDEBUG -g
endif

SOURCES = lib/main.c lib/font.c lib/mach.c lib/emu.c lib/instr.c
OBJECTS = $(SOURCES:lib/%.c=build/%.o)
TARGET = build/r8emu

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@

build/%.o: lib/%.c
	mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build