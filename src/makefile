# Compiler and flags
CC = gcc
CFLAGS = -Wall -Iheader

# Directories
SRC_DIR = c
OBJ_DIR = obj

# Source and object files
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC))
MAIN = main.c
TARGET = main

# Default target
all: $(TARGET)

# Linking target
$(TARGET): $(OBJ) $(MAIN)
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -o $@ $(MAIN) $(OBJ)

# Compile source files into object files in obj/
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -rf $(OBJ_DIR) $(TARGET)
