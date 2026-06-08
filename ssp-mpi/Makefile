GXX = g++
CPP = cpp
MPI = mpic++
OPENMP = -fopenmp
CPPFLAGS = -g -O3 -std=c++17 -Wall -Wextra
SRCS = $(shell find . -name "*.cpp")
EXEC = ssp_sequencial ssp_mpi

all: $(EXEC)

%_mpi: %_mpi.$(CPP)
	$(MPI) -o $@ $^ $(CPPFLAGS) $(OPENMP)

%_sequencial: %_sequencial.$(CPP)
	$(GXX) -o $@ $^ $(CPPFLAGS)

clean:
	rm -f $(EXEC)
