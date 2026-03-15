CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -Iinclude

SRC     = src/lexer.c src/ast.c src/main.c
TARGET  = c8051_lex

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

.PHONY: clean
