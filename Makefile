MAKEFLAGS += --no-print-directory

CXX := clang++
EXE := out
FLAGS := -I. -O3 -std=c++23

all:
	$(CXX) main.cpp parser.cpp input.cpp $(FLAGS) -o $(EXE)

run: all
	@./$(EXE)
	@$(MAKE) clean

clean:
	@rm -rf $(EXE)
