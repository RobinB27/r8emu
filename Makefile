CC = gcc
CFLAGS = -Wall -Wextra -I./lib

ifeq ($(DEBUG),1)
CFLAGS += -DDEBUG=1 -g -O0 -g3
endif

ifeq ($(COMPAT),1)
CFLAGS += -DCOMPAT=1
else
CFLAGS += -DCOMPAT=0
endif

LIBSRC = u8_rand.c font.c mach.c instr.c disp.c emu.c main.c 
DEPS = -lncurses
SOURCES = $(LIBSRC:%.c=lib/%.c)
OBJECTS = $(SOURCES:lib/%.c=build/%.o)
TARGET = build/r8emu

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(DEPS)

build/%.o: lib/%.c
	mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build