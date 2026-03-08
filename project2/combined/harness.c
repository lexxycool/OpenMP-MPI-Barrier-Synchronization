#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <omp.h>
#include <sys/time.h>
#include "gtmp.h"
#include "gtmpi.h"

extern void hybrid_barrier();

int main(int argc, char *argv[]) {
    if(argc < 2) {
        printf("Usage: %s <num_threads>\n", argv[0]);
        return 1;
    }

    int num_threads = atoi(argv[1]);
    int num_barriers = 1000;
    int num_rounds = 10;
    int provided;

    /* Initialize MPI */
    MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &provided);
    if(provided < MPI_THREAD_FUNNELED) {
        printf("MPI does not provide required thread support\n");
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    /* Initialize barriers */
    gtmpi_init(size);
    gtmp_init(num_threads);

    double total_time = 0.0;

    for(int round = 0; round < num_rounds; round++) {
        struct timeval start, end;

        /* Synchronize all MPI processes before timing */
        MPI_Barrier(MPI_COMM_WORLD);
        gettimeofday(&start, NULL);

        #pragma omp parallel num_threads(num_threads)
        {
            for(int i = 0; i < num_barriers; i++) {
                hybrid_barrier();
            }
        }

        gettimeofday(&end, NULL);

        double elapsed = (end.tv_sec - start.tv_sec) * 1000000.0;
        elapsed += (end.tv_usec - start.tv_usec);
        total_time += elapsed;
    }

    /* Finalize barriers */
    gtmp_finalize();
    gtmpi_finalize();

    if(rank == 0) {
        double avg_time_per_barrier = total_time / (num_rounds * num_barriers);
        printf("Processes: %d, Threads: %d, Avg barrier time: %.3f microseconds\n",
               size, num_threads, avg_time_per_barrier);
    }

    MPI_Finalize();
    return 0;
}
