CXX = g++
CXXFLAGS += -Wall -O3 --std=c++17
LDFLAGS += -larmadillo

RANDOM_PREFIX := ../rnd
UTILS_PREFIX := ../utils
INC += -I$(RANDOM_PREFIX) -I$(UTILS_PREFIX)

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S), Darwin)
	BREW_PREFIX := $(shell brew --prefix)
	INC += -I$(BREW_PREFIX)/include
	LDFLAGS += -L$(BREW_PREFIX)/lib
endif

.PHONY: all build clean clean-all 08.1 08.2

# MAIN

all: 08.1 08.2
build: 08.1.exe 08.2.exe

# MISC

clean:
	rm -rf build/ *.exe seed.out
clean-all: clean
	rm -rf data/

# EXERCISE 1

08.1: 08.1.exe
	@mkdir -p data
	@./08.1.exe

08.1.exe: build/08.1.o build/random.o
	$(CXX) build/08.1.o build/random.o -o 08.1.exe
build/08.1.o: 08.1.cpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c 08.1.cpp -o build/08.1.o $(CXXFLAGS) $(INC)

# EXERCISE 2

08.2: 08.2.exe
	@mkdir -p data
	@./08.2.exe

08.2.exe: build/08.2.o build/random.o
	$(CXX) build/08.2.o build/random.o -o 08.2.exe
build/08.2.o: 08.2.cpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c 08.2.cpp -o build/08.2.o $(CXXFLAGS) $(INC)

# RANDOM

build/random.o: $(RANDOM_PREFIX)/random.cpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c $(RANDOM_PREFIX)/random.cpp -o build/random.o $(CXXFLAGS) $(INC)
