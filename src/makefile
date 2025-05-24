# Makefile

CC = gcc
CFLAGS = -Wall -Iheader

SRC_DIR = c
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(SRC:.c=.o)
MAIN = main.c
TARGET = main

all: $(TARGET)

$(TARGET): $(OBJ) $(MAIN)
	$(CC) $(CFLAGS) -o $@ $(MAIN) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(SRC_DIR)/*.o $(TARGET)
