# CPP standard
CPP_STANDARD = -std=c++17
# Compiler
CC = g++
# Compiler flags
CFLAGS = -Wall -Wextra $(CPP_STANDARD)
# Source files
SRCS = main.cpp src/*.cpp
# Include directories
INCLUDES = -Iinclude

# Output executable
TARGET = main

# Build the target
all: $(TARGET)
$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS) $(INCLUDES)