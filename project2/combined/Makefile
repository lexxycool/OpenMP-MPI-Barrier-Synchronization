MPICC = mpicc

OMPFLAGS = -fopenmp
OMPLIBS = -lgomp

CFLAGS = -g -std=gnu99 -I. -I../omp -I../mpi -Wall $(OMPFLAGS)
LDLIBS = $(OMPLIBS) -lm

all: combined 

# Source files
SRCS = combined.c harness.c ../omp/gtmp2.c ../mpi/gtmpi2.c
OBJS = combined.o harness.o gtmp2.o gtmpi2.o

%.o: %.c
	$(MPICC) -c $(CFLAGS) $< -o $@

gtmp2.o: ../omp/gtmp2.c
	$(MPICC) -c $(CFLAGS) $< -o $@

gtmpi2.o: ../mpi/gtmpi2.c
	$(MPICC) -c $(CFLAGS) $< -o $@

combined: $(OBJS) 
	$(MPICC) -o $@ $(CFLAGS) $(LDFLAGS) $^ $(LDLIBS)

clean:
	rm -rf *.o *.dSYM combined

