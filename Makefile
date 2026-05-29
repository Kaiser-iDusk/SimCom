CXX = g++
CXXFLAGS = -g -std=c++17 -Iinclude

# Find all core cpp files by excluding the testers
SRCS = $(filter-out %_tester.cpp, $(wildcard *.cpp))
OBJS = $(patsubst %.cpp, bin/%.o, $(SRCS))

.PHONY: all clean
.SECONDARY:

all:
	@echo "Please specify a tester target to build."
	@echo "Examples:"
	@echo "  make lex_tester"
	@echo "  make parse_tester"
	@echo "  make interpret_tester"
	@echo ""
	@echo "Other commands:"
	@echo "  make clean    (Removes bin directory and compiled executables)"

# Create bin directory if it doesnt exist
bin:
	mkdir -p bin

# Rule to compile every core .cpp into bin/*.o
bin/%.o: %.cpp | bin
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Rule to compile a tester executable into bin/
bin/%_tester: %_tester.cpp $(OBJS) | bin
	$(CXX) $(CXXFLAGS) -o $@ $^

# Alias so user can just type `make lex_tester`
%_tester: bin/%_tester
	@echo "Successfully compiled $@ into bin/"

clean:
	rm -rf bin
