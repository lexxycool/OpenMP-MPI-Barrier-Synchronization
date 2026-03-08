#include <stdlib.h>
#include <mpi.h>
#include <stdio.h>
#include <math.h>
#include "gtmpi.h"

static int nprocs;
static int rank;
static int rounds;

void gtmpi_init(int num_processes){
    nprocs = num_processes;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    rounds = 0;
    int temp = 1;
    while(temp < nprocs) {
        temp <<= 1;
        rounds++;
    }

}

void gtmpi_barrier(){
    int dummy = 1;
    MPI_Status status;

    for(int k = 0; k < rounds; k++) {
        int distance = 1 << k;

        int send_to = (rank + distance) % nprocs;
        int recv_from = (rank - distance + nprocs) % nprocs;

        /*Send to partner*/
        MPI_Send(&dummy, 1, MPI_INT, send_to, k, MPI_COMM_WORLD);

        /*Receive from partner*/
        MPI_Recv(&dummy, 1, MPI_INT, recv_from, k, MPI_COMM_WORLD, &status);

    }

}

void gtmpi_finalize(){

}
