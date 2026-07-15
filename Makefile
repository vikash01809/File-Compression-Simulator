# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Source and output
SRC_DIR = src
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/huffman.cpp
TARGET = compressor

# Default target
all: $(TARGET)

$(TARGET): $(SOURCES) $(SRC_DIR)/huffman.h
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

# Clean up build artifacts
clean:
	rm -f $(TARGET) $(TARGET).exe *.o

# Run the program
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
