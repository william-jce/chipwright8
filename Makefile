CC = clang
CFLAGS = -std=c23 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -fno-sanitize-recover=all
TARGET = chipwright8
SRC = src/main.c src/chip8.c

$(TARGET): $(SRC) src/chip8.h
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: clean
