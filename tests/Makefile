# Makefile for Hanoi Tower Test Suite
# This Makefile compiles and runs the test suite for the Hanoi Tower project

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -I../engine -I../client -I../dependencies/glm/include -I../dependencies/freeglut/include -I../dependencies/freeimage/include

# Linker settings
LDFLAGS = -L../x64/Debug
LIBS = -lengine

# Directories
BUILD_DIR = build
SRC_DIR = .
ENGINE_DIR = ../engine
CLIENT_DIR = ../client

# Source files
TEST_SOURCES = main_test.cpp \
               test_utils.cpp \
               test_node.cpp \
               test_material.cpp \
               test_list.cpp \
               test_hanoi.cpp \
               ../client/hanoi.cpp

# Object files
TEST_OBJECTS = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(TEST_SOURCES))

# Output executable
TEST_EXECUTABLE = run_tests

# Default target
all: $(TEST_EXECUTABLE)

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile test sources
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Link test executable
$(TEST_EXECUTABLE): $(TEST_OBJECTS)
	$(CXX) $(TEST_OBJECTS) $(LDFLAGS) $(LIBS) -o $(TEST_EXECUTABLE)

# Run tests
test: $(TEST_EXECUTABLE)
	@echo "Running test suite..."
	@./$(TEST_EXECUTABLE)

# Run tests with memory leak detection (if valgrind is available)
test-valgrind: $(TEST_EXECUTABLE)
	@echo "Running test suite with valgrind..."
	@valgrind --leak-check=full --show-leak-kinds=all ./$(TEST_EXECUTABLE)

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR) $(TEST_EXECUTABLE)

# Rebuild everything
rebuild: clean all

# Help target
help:
	@echo "Hanoi Tower Test Suite - Makefile Help"
	@echo ""
	@echo "Available targets:"
	@echo "  make              - Build the test suite"
	@echo "  make test         - Build and run tests"
	@echo "  make test-valgrind- Run tests with memory leak detection"
	@echo "  make clean        - Remove build artifacts"
	@echo "  make rebuild      - Clean and rebuild everything"
	@echo "  make help         - Show this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make test         # Compile and run all tests"
	@echo "  make clean test   # Clean rebuild and run tests"

.PHONY: all test test-valgrind clean rebuild help

