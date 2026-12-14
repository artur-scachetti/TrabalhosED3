CC = gcc
CFLAGS = -Wall -Wextra -Iinclude

SRC = $(wildcard *.c lib/*.c lib/funcs/*.c lib/tools/*.c)

TARGET = programaTrab

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run:
	./$(TARGET)
