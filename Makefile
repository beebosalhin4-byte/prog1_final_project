CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11 -Iinclude -g

SRC     := $(wildcard src/*.c)
OBJ     := $(SRC:src/%.c=build/%.o)
HEADERS := $(wildcard include/*.h)
TARGET  := minivim #later we run "./minivim <filename>" in the terminal

.PHONY: all debug clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: src/%.c $(HEADERS) | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

debug:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer"

clean:
	rm -rf build $(TARGET)
