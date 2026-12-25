# Compiler
CXX = clang++

# Compiler flags
CXXFLAGS = -std=c++23 -Wall -Wextra -g -O2

# Target: 
TARGET = main

# Source Directories
SRC_DIRS = \
	. \
	order \
	orderbook

# Source Files:
SOURCE_FILES = $(foreach dir, $(SRC_DIRS), $(wildcard $(dir)/*.cpp))
HEADER_FILES = $(foreach dir, $(SRC_DIRS), $(wildcard $(dir)/*.h))

# Object Files:
OBJECT_FILES = $(SOURCE_FILES:.cpp=.o)

all: $(TARGET) run clean

# Target for Building the main
# EX: g++ -c main.cpp -o main.o
$(TARGET): $(OBJECT_FILES)
	$(CXX) $(CXXFLAGS) $(OBJECT_FILES) -o $(TARGET)

# Rules to compile .cpp files into .o object files
%.o: %.cpp $(HEADER_FILES)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run main Program. 
run: $(TARGET)
	./$(TARGET)

# Time the dataset and add a row to results.csv
graph: $(TARGET)
	./$(TARGET) --record
	

# Clean rule to remove generated files
clean:
	rm -f $(TARGET) $(OBJECT_FILES)