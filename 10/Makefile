CXX = mpic++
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

CPU_COUNT := $(shell nproc)

.PHONY: all build clean clean-all 10.1 10.2.1 10.2.2

# MAIN

all: build
	@+$(MAKE) 10.1
	@+$(MAKE) 10.2
build: 10.1.exe 10.2.exe

# MISC

clean:
	rm -rf build/ *.exe seed.out
clean-all: clean
	rm -rf data/

# EXERCISE 1

10.1: 10.1.exe
	@mkdir -p data
	@mpiexec -n $(CPU_COUNT) --use-hwthread-cpus ./10.1.exe

10.1.exe: build/10.1.o build/random.o
	$(CXX) build/10.1.o build/random.o -o 10.1.exe
build/10.1.o: 10.1.cpp tsp.hpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c 10.1.cpp -o build/10.1.o $(CXXFLAGS) $(INC)

# EXERCISE 2

10.2: 10.2.exe
	@+$(MAKE) 10.2.1
	@+$(MAKE) 10.2.2

10.2.exe: 10.2.1.exe 10.2.2.exe

## EXERCISE 2.1

10.2.1: 10.2.1.exe
	@mkdir -p data
	@mpiexec -n $(CPU_COUNT) --use-hwthread-cpus ./10.2.1.exe

10.2.1.exe: build/10.2.1.o build/random.o
	$(CXX) build/10.2.1.o build/random.o -o 10.2.1.exe
build/10.2.1.o: 10.2.1.cpp tsp.hpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c 10.2.1.cpp -o build/10.2.1.o $(CXXFLAGS) $(INC)

## EXERCISE 2.2

10_2_2_IDS := $(shell seq 0 $$(( $(CPU_COUNT) - 1 )))

10.2.2: $(10_2_2_IDS)

$(10_2_2_IDS): 10.2.2.exe
	@mkdir -p data
	@./10.2.2.exe $@

10.2.2.exe: build/10.2.2.o build/random.o
	$(CXX) build/10.2.2.o build/random.o -o 10.2.2.exe
build/10.2.2.o: 10.2.2.cpp tsp.hpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c 10.2.2.cpp -o build/10.2.2.o $(CXXFLAGS) $(INC)

# RANDOM

build/random.o: $(RANDOM_PREFIX)/random.cpp $(RANDOM_PREFIX)/random.hpp
	@mkdir -p build
	$(CXX) -c $(RANDOM_PREFIX)/random.cpp -o build/random.o $(CXXFLAGS) $(INC)
