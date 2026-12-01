CC = gcc
CFLAGS = -std=c99 -D_POSIX_C_SOURCE=200809L -DNCURSES_WIDECHAR=1 -Wall -Wextra -Wpedantic -Wshadow -I./lib

ifeq ($(DEBUG),1)
CFLAGS += -DDEBUG=1 -g -O0 -g3
endif

ifeq ($(SANITIZE),1)
CFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all
LDFLAGS += -fsanitize=address,undefined
endif

ifeq ($(COMPAT),1)
CFLAGS += -DCOMPAT=1
else
CFLAGS += -DCOMPAT=0
endif

LIBSRC = u8_rand.c font.c mach.c instr.c input.c disp.c layout.c emu.c main.c 
DEPS = -lncursesw
SOURCES = $(LIBSRC:%.c=lib/%.c)
OBJECTS = $(SOURCES:lib/%.c=build/%.o)
TARGET = build/r8emu

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) $(OBJECTS) -o $@ $(DEPS)

build/%.o: lib/%.c
	mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build