GXX = g++
CPP = cpp
OPENMP = -fopenmp
CPPFLAGS = -g -O3 -std=c++17 -Wall -Wextra
SRCS = $(shell find . -name "*.cpp")
EXEC = ssp_paralelo ssp_sequencial ssp_mod_sequencial

all: $(EXEC)

%_paralelo: %_paralelo.$(CPP)
	$(GXX) -o $@ $^ $(CPPFLAGS) $(OPENMP)

%_sequencial: %_sequencial.$(CPP)
	$(GXX) -o $@ $^ $(CPPFLAGS)

clean:
	rm -f $(EXEC)
