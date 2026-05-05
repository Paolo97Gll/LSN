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

.PHONY: all build clean clean-all 02.1 02.2

# MAIN

all: 02.1 02.2
build: 02.1.exe 02.2.exe

# MISC

clean:
	rm -rf build/ *.exe seed.out
clean-all: clean
	rm -rf data/

# EXERCISE 1

02.1: 02.1.exe
	@mkdir -p data
	@./02.1.exe

02.1.exe: build/02.1.o build/random.o
	$(CXX) build/02.1.o build/random.o -o 02.1.exe
build/02.1.o: 02.1.cpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c 02.1.cpp -o build/02.1.o $(CXXFLAGS) $(INC)

# EXERCISE 2

02.2: 02.2.exe
	@mkdir -p data
	@./02.2.exe

02.2.exe: build/02.2.o build/random.o
	$(CXX) build/02.2.o build/random.o -o 02.2.exe
build/02.2.o: 02.2.cpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c 02.2.cpp -o build/02.2.o $(CXXFLAGS) $(INC)

# RANDOM

build/random.o: $(RANDOM_PREFIX)/random.cpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c $(RANDOM_PREFIX)/random.cpp -o build/random.o $(CXXFLAGS) $(INC)
