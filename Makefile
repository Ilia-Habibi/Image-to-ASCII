# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
LDFLAGS = -lm

# Directories
SRC_DIR = src
BUILD_DIR = build

# Source files and target
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/converter.c
TARGET = $(BUILD_DIR)/img2ascii

# Default target
all: $(BUILD_DIR) $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS) $(LDFLAGS)

# Clean build files
clean:
	rm -rf $(BUILD_DIR)

# Rebuild from scratch
rebuild: clean all

.PHONY: all clean rebuild
