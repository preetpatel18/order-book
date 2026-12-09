CXXFLAGS ?= -std=c++17
SOURCES := main.cpp orderbook.cpp order.cpp
OBJ_DIR := tempFiles
OBJECTS := $(SOURCES:%.cpp=$(OBJ_DIR)/%.o)
PROGRAM := $(OBJ_DIR)/main

.PHONY: main run
main: $(PROGRAM)

$(PROGRAM): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $(OBJECTS) $(LDLIBS) -o $@

$(OBJ_DIR)/%.o: %.cpp orderbook.h order.h | $(OBJ_DIR)
	$(CXX) $(CPPFLAGS) -I. $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $@

run: $(PROGRAM)
	./$(PROGRAM)
