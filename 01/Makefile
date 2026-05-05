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

.PHONY: all build clean clean-all 01.1 01.2 01.3

# MAIN

all: 01.1 01.2 01.3
build: 01.1.exe 01.2.exe 01.3.exe

# MISC

clean:
	rm -rf build/ *.exe seed.out
clean-all: clean
	rm -rf data/

# EXERCISE 1

01.1: 01.1.exe
	@mkdir -p data
	@./01.1.exe

01.1.exe: build/01.1.o build/random.o
	$(CXX) build/01.1.o build/random.o -o 01.1.exe
build/01.1.o: 01.1.cpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c 01.1.cpp -o build/01.1.o $(CXXFLAGS) $(INC)

# EXERCISE 2

01.2: 01.2.exe
	@mkdir -p data
	@./01.2.exe

01.2.exe: build/01.2.o build/random.o
	$(CXX) build/01.2.o build/random.o -o 01.2.exe
build/01.2.o: 01.2.cpp $(RANDOM_PREFIX)/random.hpp $(UTILS_PREFIX)/enumerate.hpp
	@mkdir -p build
	$(CXX) -c 01.2.cpp -o build/01.2.o $(CXXFLAGS) $(INC)

# EXERCISE 3

01.3: 01.3.exe
	@mkdir -p data
	@./01.3.exe

01.3.exe: build/01.3.o build/random.o
	$(CXX) build/01.3.o build/random.o -o 01.3.exe
build/01.3.o: 01.3.cpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c 01.3.cpp -o build/01.3.o $(CXXFLAGS) $(INC)

# RANDOM

build/random.o: $(RANDOM_PREFIX)/random.cpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c $(RANDOM_PREFIX)/random.cpp -o build/random.o $(CXXFLAGS) $(INC)
