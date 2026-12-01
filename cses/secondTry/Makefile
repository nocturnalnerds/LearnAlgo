# Simple Makefile to compile and run C++ code in the current directory

CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2

SOURCES := $(wildcard *.cpp)
EXECUTABLES := $(SOURCES:.cpp=)

# Default target: build all executables
all: $(EXECUTABLES)

# Compile rule for each .cpp file
%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

# Run specific executable with optional args
run: all
	@if [ -z "$(file)" ]; then \
		echo "Usage: make run file=<executable> [args=\"...\"]"; \
		echo "Available executables:"; \
		ls -1 $(EXECUTABLES); \
	else \
		echo "Running ./$(file) $(args)"; \
		./$(file) $(args); \
	fi

# Clean up compiled executables
clean:
	rm -f $(EXECUTABLES)
