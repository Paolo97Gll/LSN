CXX = g++
CXXFLAGS = -Wall -O3 --std=c++20

RANDOM_PREFIX := ../rnd
UTILS_PREFIX := ../utils
INC += -I$(RANDOM_PREFIX) -I$(UTILS_PREFIX)

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S), Darwin)
	BREW_PREFIX := $(shell brew --prefix)
	INC += -I$(BREW_PREFIX)/include
	LDFLAGS += -L$(BREW_PREFIX)/lib
endif

.PHONY: all build clean clean-all 09.1

# MAIN

all: 09.1
build: 09.1.exe

# MISC

clean:
	rm -rf build/ *.exe seed.out
clean-all: clean
	rm -rf data/

# EXERCISE 1

09.1: 09.1.exe
	@mkdir -p data
	@./09.1.exe

09.1.exe: build/09.1.o build/random.o
	$(CXX) build/09.1.o build/random.o -o 09.1.exe
build/09.1.o: 09.1.cpp tsp.hpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c 09.1.cpp -o build/09.1.o $(CXXFLAGS) $(INC)

# RANDOM

build/random.o: $(RANDOM_PREFIX)/random.cpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c $(RANDOM_PREFIX)/random.cpp -o build/random.o $(CXXFLAGS) $(INC)
