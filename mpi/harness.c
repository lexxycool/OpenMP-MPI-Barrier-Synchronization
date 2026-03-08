#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <sys/time.h>
#include "gtmpi.h"

int main(int argc, char** argv)
{
  int num_processes;
  int num_barriers = 1000;  // Number of barriers per round
  int num_rounds = 10;      // Number of rounds to average
  int rank;

  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  
  if (argc < 2){
    fprintf(stderr, "Usage: ./harness [NUM_PROCS]\n");
    exit(EXIT_FAILURE);
  }

  num_processes = strtol(argv[1], NULL, 10);

  gtmpi_init(num_processes);
  
  double total_time = 0.0;
  
  // Run multiple rounds to account for variation
  for (int round = 0; round < num_rounds; round++) {
    struct timeval start, end;
    
    // Start timing (all processes)
    MPI_Barrier(MPI_COMM_WORLD); // Synchronize before timing
    gettimeofday(&start, NULL);
    
    // Run barrier multiple times for better precision
    for(int k = 0; k < num_barriers; k++){
      gtmpi_barrier();
    }
    
    // End timing
    gettimeofday(&end, NULL);
    
    // Calculate elapsed time in microseconds
    double elapsed = (end.tv_sec - start.tv_sec) * 1000000.0;
    elapsed += (end.tv_usec - start.tv_usec);
    total_time += elapsed;
  }
  
  // Calculate average time per barrier
  double avg_time_per_barrier = total_time / (num_rounds * num_barriers);
  
  // Only rank 0 prints (or collect all times and print max/avg)
  if (rank == 0) {
    printf("Processes: %d, Avg barrier time: %.3f microseconds\n", 
           num_processes, avg_time_per_barrier);
  }
  
  gtmpi_finalize();  
  MPI_Finalize();

  return 0;
}
