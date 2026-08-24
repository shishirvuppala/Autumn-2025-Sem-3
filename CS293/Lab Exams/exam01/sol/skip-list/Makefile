# Makefile
SHELL := /bin/bash

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -g -Wall -Wextra -std=c++20

# Executable
EXEC = skip-list

# Source files
SOURCES = $(EXEC).cpp utils.cpp main.cpp

# Object files
OBJECTS = $(SOURCES:.cpp=.o)

# Number of Test Cases
NUM_TEST_CASES = 9

# Testcase Files
TCDIR = tests

DATA = times.dat

PLOT = plot.png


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
	@for i in `seq 1 $(NUM_TEST_CASES)`; do \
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

manual: $(EXEC)
	./$(EXEC)

# Clean up object files and executables
clean:
	- rm -f $(OBJECTS) $(EXEC) *.o manual.txt times.dat plot.gp output.txt plot.png
	find . -type f -name '*~' -exec rm {} +

# Plot the time for test-case vs number of levels plot for test-6 
plot: $(EXEC)
	@rm -f $(DATA)
	@echo -e "\033[0;35mExecution should take around a minute for test10-1 to test10-10.\033[0m\n"
	@for level in `seq 1 9`; do \
		echo -e "\033[0;36mCurrent MAX_LEVEL: \033[0m"; \
		head -1 $(TCDIR)/test00-$$level/input.txt;\
		./$(EXEC) < $(TCDIR)/test00-$$level/input.txt >output.txt 2>> $(DATA); \
	done
	@python3 ./plot.py
	@-rm -f times.dat


.PHONY: all build runtests
