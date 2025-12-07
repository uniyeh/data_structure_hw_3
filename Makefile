# Makefile for HW3 - BST vs Hash Table Comparison

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET = main
SOURCES = main.cpp
HEADERS = Entry.h BST.h HashTable.h

.PHONY: all clean run plot

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

plot: results.csv
	python3 plot_results.py

test: $(TARGET)
	./$(TARGET)
	python3 plot_results.py

clean:
	rm -f $(TARGET)
	rm -f results.csv
	rm -rf plots/
	rm -f *.o

help:
	@echo "Available targets:"
	@echo "  make         - Compile the program"
	@echo "  make run     - Compile and run the program"
	@echo "  make plot    - Generate plots from results.csv"
	@echo "  make test    - Run program and generate plots"
	@echo "  make clean   - Remove generated files"
	@echo "  make help    - Show this help message"
