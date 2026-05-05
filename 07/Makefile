CXX = g++
CXXFLAGS += -Wall -O3 --std=c++17

.PHONY: all build clean clean-all

# MAIN

all: 07.2 07.3 07.4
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

07.2: 07.2.eq 07.2.run

07.2.eq: 07.2.input.gas.eq 07.2.input.liquid.eq 07.2.input.solid.eq
07.2.input.gas.eq: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.2/input.gas.eq.in
07.2.input.liquid.eq: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.2/input.liquid.eq.in
07.2.input.solid.eq: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.2/input.solid.eq.in

07.2.run: 07.2.input.gas 07.2.input.liquid 07.2.input.solid
07.2.input.gas: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.2/input.gas.in
07.2.input.liquid: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.2/input.liquid.in
07.2.input.solid: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.2/input.solid.in

# EXERCISE 3

07.3: 07.3.input.gas 07.3.input.liquid 07.3.input.solid
07.3.input.gas: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.3/input.gas.in
07.3.input.liquid: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.3/input.liquid.in
07.3.input.solid: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.3/input.solid.in

# EXERCISE 4

07.4: 07.4.nve 07.4.nvt

07.4.nve: 07.4.nve.eq 07.4.nve.run
07.4.nvt: 07.4.nvt.eq 07.4.nvt.run

07.4.eq: 07.4.nve.eq 07.4.nvt.eq
07.4.run: 07.4.nve.run 07.4.nvt.run

07.4.nve.eq: 07.4.nve.input.gas.eq 07.4.nve.input.liquid.eq 07.4.nve.input.solid.eq
07.4.nve.input.gas.eq: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.4/input.nve.gas.eq.in
07.4.nve.input.liquid.eq: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.4/input.nve.liquid.eq.in
07.4.nve.input.solid.eq: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.4/input.nve.solid.eq.in

07.4.nve.run: 07.4.nve.input.gas 07.4.nve.input.liquid 07.4.nve.input.solid
07.4.nve.input.gas: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.4/input.nve.gas.in
07.4.nve.input.liquid: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.4/input.nve.liquid.in
07.4.nve.input.solid: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.4/input.nve.solid.in

07.4.nvt.eq: 07.4.nvt.input.gas.eq 07.4.nvt.input.liquid.eq 07.4.nvt.input.solid.eq
07.4.nvt.input.gas.eq: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.4/input.nvt.gas.eq.in
07.4.nvt.input.liquid.eq: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.4/input.nvt.liquid.eq.in
07.4.nvt.input.solid.eq: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.4/input.nvt.solid.eq.in

07.4.nvt.run: 07.4.nvt.input.gas 07.4.nvt.input.liquid 07.4.nvt.input.solid
07.4.nvt.input.gas: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.4/input.nvt.gas.in
07.4.nvt.input.liquid: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.4/input.nvt.liquid.in
07.4.nvt.input.solid: NVE_NVT.exe
	@mkdir -p data
	@./NVE_NVT.exe input/07.4/input.nvt.solid.in
