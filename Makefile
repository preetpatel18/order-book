Directories = .

main: $(Directories)/*.cpp $(Directories)/*.h
	$(CXX) -std=c++17 -I$(Directories) $(Directories)/*.cpp -o main

.PHONY: run
run: main
	./main
