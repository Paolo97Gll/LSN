CXX = g++
CXXFLAGS += -Wall -O3 --std=c++17

.PHONY: all build clean clean-all

# MAIN

all: 04.2
build: NVE_NVT.exe

# MISC

clean:
	rm -rf build/ *.exe *.out seed.out
clean-all: clean
	rm -rf data/

# BUILD

NVE_NVT.exe: build/MD_MC.o build/random.o
	$(CXX) build/MD_MC.o build/random.o -o NVE_NVT.exe
build/MD_MC.o: MD_MC.cpp random.h
	@mkdir -p build
	$(CXX) -c MD_MC.cpp -o build/MD_MC.o $(CXXFLAGS)
build/random.o: random.cpp random.h
	@mkdir -p build
	$(CXX) -c random.cpp -o build/random.o $(CXXFLAGS)

# EXERCISE 2

04.2: 04.2.eq 04.2.run

04.2.eq: 04.2.argon.gas.eq 04.2.argon.liquid.eq 04.2.argon.solid.eq
04.2.argon.gas.eq: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe argon.gas.eq.in
04.2.argon.liquid.eq: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe argon.liquid.eq.in
04.2.argon.solid.eq: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe argon.solid.eq.in

04.2.run: 04.2.argon.gas 04.2.argon.liquid 04.2.argon.solid
04.2.argon.gas: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe argon.gas.in
04.2.argon.liquid: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe argon.liquid.in
04.2.argon.solid: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe argon.solid.in
