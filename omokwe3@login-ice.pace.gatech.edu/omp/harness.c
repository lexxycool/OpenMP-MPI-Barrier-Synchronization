#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <sys/time.h>
#include "gtmp.h"

int main(int argc, char** argv)
{
  int num_threads;
  int num_barriers = 1000;  // Number of barriers per round
  int num_rounds = 10;      // Number of rounds to average

  if (argc < 2){
    fprintf(stderr, "Usage: ./harness [NUM_THREADS]\n");
    exit(EXIT_FAILURE);
  }
  num_threads = strtol(argv[1], NULL, 10);

  omp_set_dynamic(0);
  if (omp_get_dynamic())
    printf("Warning: dynamic adjustment of threads has been set\n");

  omp_set_num_threads(num_threads);
  
  gtmp_init(num_threads);

  double total_time = 0.0;
  
  // Run multiple rounds to account for variation
  for (int round = 0; round < num_rounds; round++) {
    struct timeval start, end;
    
    // Start timing
    gettimeofday(&start, NULL);
    
#pragma omp parallel shared(num_threads)
    {
      // Run barrier multiple times for better precision
      for(int i = 0; i < num_barriers; i++){
        gtmp_barrier();
      }
    }
    
    // End timing
    gettimeofday(&end, NULL);
    
    // Calculate elapsed time in microseconds
    double elapsed = (end.tv_sec - start.tv_sec) * 1000000.0;
    elapsed += (end.tv_usec - start.tv_usec);
    total_time += elapsed;
  }
  
  gtmp_finalize();
  
  // Calculate average time per barrier
  double avg_time_per_barrier = total_time / (num_rounds * num_barriers);
  
  printf("Threads: %d, Avg barrier time: %.3f microseconds\n", 
         num_threads, avg_time_per_barrier);

  return 0;
}
