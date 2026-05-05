CXX = g++
CXXFLAGS += -Wall -O3 --std=c++17

.PHONY: all build clean clean-all

# MAIN

all: 06.1-eq 06.1-run
build: Monte_Carlo_ISING_1D.exe

# MISC

clean:
	rm -rf build/ *.exe seed.out
clean-all: clean
	rm -rf data/

# BUILD

Monte_Carlo_ISING_1D.exe : build/Monte_Carlo_ISING_1D.o build/random.o
	$(CXX) build/random.o build/Monte_Carlo_ISING_1D.o -o Monte_Carlo_ISING_1D.exe
build/Monte_Carlo_ISING_1D.o : Monte_Carlo_ISING_1D.cpp
	@mkdir -p build
	$(CXX) -c Monte_Carlo_ISING_1D.cpp -o build/Monte_Carlo_ISING_1D.o $(CXXFLAGS)
build/random.o : random.cpp random.h
	@mkdir -p build
	$(CXX) -c random.cpp -o build/random.o $(CXXFLAGS)

# EXERCISE 1

06.1-run: 06.1.step1 06.1.step2 06.1.step3 06.1.step4 06.1.step5 06.1.step6 06.1.step7 06.1.step8 06.1.step9 06.1.step10 06.1.step11 06.1.step12 06.1.step13 06.1.step14 06.1.step15 06.1.step16 06.1.step17 06.1.step18 06.1.step19 06.1.step20 06.1.step21 06.1.step22 06.1.step23 06.1.step24 06.1.step25 06.1.step26 06.1.step27 06.1.step28 06.1.step29 06.1.step30 06.1.step31 06.1.step32 06.1.step33 06.1.step34 06.1.step35 06.1.step36 06.1.step37 06.1.step38 06.1.step39 06.1.step40

06.1.step1: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.gibbs.in0
06.1.step2: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.gibbs.in1
06.1.step3: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.gibbs.in2
06.1.step4: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.gibbs.in3
06.1.step5: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.gibbs.in4
06.1.step6: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.gibbs.in5
06.1.step7: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.gibbs.in6
06.1.step8: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.gibbs.in7
06.1.step9: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.gibbs.in8
06.1.step10: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.gibbs.in9
06.1.step11: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.metro.in0
06.1.step12: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.metro.in1
06.1.step13: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.metro.in2
06.1.step14: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.metro.in3
06.1.step15: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.metro.in4
06.1.step16: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.metro.in5
06.1.step17: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.metro.in6
06.1.step18: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.metro.in7
06.1.step19: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.metro.in8
06.1.step20: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.metro.in9
06.1.step21: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.gibbs.in0
06.1.step22: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.gibbs.in1
06.1.step23: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.gibbs.in2
06.1.step24: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.gibbs.in3
06.1.step25: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.gibbs.in4
06.1.step26: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.gibbs.in5
06.1.step27: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.gibbs.in6
06.1.step28: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.gibbs.in7
06.1.step29: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.gibbs.in8
06.1.step30: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.gibbs.in9
06.1.step31: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.metro.in0
06.1.step32: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.metro.in1
06.1.step33: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.metro.in2
06.1.step34: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.metro.in3
06.1.step35: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.metro.in4
06.1.step36: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.metro.in5
06.1.step37: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.metro.in6
06.1.step38: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.metro.in7
06.1.step39: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.metro.in8
06.1.step40: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.run.h.metro.in9

06.1-eq: 06.1.step41 06.1.step42 06.1.step43 06.1.step44 06.1.step45 06.1.step46 06.1.step47 06.1.step48 06.1.step49 06.1.step50 06.1.step51 06.1.step52 06.1.step53 06.1.step54 06.1.step55 06.1.step56 06.1.step57 06.1.step58 06.1.step59 06.1.step60 06.1.step61 06.1.step62 06.1.step63 06.1.step64 06.1.step65 06.1.step66 06.1.step67 06.1.step68 06.1.step69 06.1.step70 06.1.step71 06.1.step72 06.1.step73 06.1.step74 06.1.step75 06.1.step76 06.1.step77 06.1.step78 06.1.step79 06.1.step80

06.1.step41: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.gibbs.in0
06.1.step42: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.gibbs.in1
06.1.step43: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.gibbs.in2
06.1.step44: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.gibbs.in3
06.1.step45: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.gibbs.in4
06.1.step46: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.gibbs.in5
06.1.step47: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.gibbs.in6
06.1.step48: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.gibbs.in7
06.1.step49: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.gibbs.in8
06.1.step50: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.gibbs.in9
06.1.step51: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.metro.in0
06.1.step52: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.metro.in1
06.1.step53: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.metro.in2
06.1.step54: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.metro.in3
06.1.step55: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.metro.in4
06.1.step56: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.metro.in5
06.1.step57: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.metro.in6
06.1.step58: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.metro.in7
06.1.step59: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.metro.in8
06.1.step60: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.metro.in9
06.1.step61: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.gibbs.in0
06.1.step62: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.gibbs.in1
06.1.step63: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.gibbs.in2
06.1.step64: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.gibbs.in3
06.1.step65: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.gibbs.in4
06.1.step66: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.gibbs.in5
06.1.step67: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.gibbs.in6
06.1.step68: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.gibbs.in7
06.1.step69: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.gibbs.in8
06.1.step70: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.gibbs.in9
06.1.step71: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.metro.in0
06.1.step72: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.metro.in1
06.1.step73: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.metro.in2
06.1.step74: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.metro.in3
06.1.step75: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.metro.in4
06.1.step76: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.metro.in5
06.1.step77: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.metro.in6
06.1.step78: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.metro.in7
06.1.step79: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.metro.in8
06.1.step80: Monte_Carlo_ISING_1D.exe
	@mkdir -p data
	@./Monte_Carlo_ISING_1D.exe inputs/input.eq.h.metro.in9
