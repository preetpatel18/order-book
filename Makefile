# Compiler
CXX = clang++

# Compiler flags
CXXFLAGS = -std=c++23 -Wall -Wextra -g

# Target: 
TARGET = main

# Source Files:
SOURCE_FILES = $(wildcard $(SRC_DIR)/*.cpp)
HEADER_FILES = $(wildcard $(SRC_DIR)/*.h)

# Object Files:
OBJECT_FILES = $(SOURCE_FILES:.cpp=.o)

all: $(TARGET) run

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

# Clean rule to remove generated files
clean:
	rm -f $(TARGET) *.o
