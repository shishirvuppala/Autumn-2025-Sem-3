# Makefile
SHELL := /bin/bash

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -g -Wall -Wextra -std=c++20

# Executable
EXEC = treap

# Source files
SOURCES = $(EXEC).cpp utils.cpp main.cpp

# Object files
OBJECTS = $(SOURCES:.cpp=.o)

# Number of Test Cases
NUM_TEST_CASES = 16

START = 1
END = $(NUM_TEST_CASES)

# Testcase Files
TCDIR = tests

# Default target build exec
all: build runtests

# Build target
build: $(EXEC)

# Link object files to create the executable
$(EXEC): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(EXEC) $(OBJECTS)

# Compile source files to object files
%.o: %.cpp dictionary.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run test cases (mode 3 for test handler)
runtests: $(EXEC)
	@echo -e "Running Test Cases"
	@for i in `seq $(START) $(END)`; do \
		echo -e "\033[0;36m\nTestcase $$i\033[0m"; \
		./$(EXEC) < $(TCDIR)/test$$i/input.txt > output.txt; \
		if diff -Bw output.txt $(TCDIR)/test$$i/output.txt > /dev/null; then \
			echo -e "\033[0;32mPASSED\033[0m"; \
		else \
			echo -e "diff -Bw output.txt $(TCDIR)/test$$i/output.txt"; \
			diff -Bw output.txt $(TCDIR)/test$$i/output.txt | head -n 20; \
			echo -e "\033[0;31mFAILED\033[0m"; \
		fi \
	done
	@rm -f output.txt

runtests_a:
	$(MAKE) runtests START=1 END=8

runtests_b:
	$(MAKE) runtests START=9 END=12

runtests_c:
	$(MAKE) runtests START=13 END=16

manual: $(EXEC)
	./$(EXEC)

# Clean up object files and executables
clean:
	- rm -f $(OBJECTS) $(EXEC) *.o manual.txt output.txt
	find . -type f -name '*~' -exec rm {} +

.PHONY: all build runtests
