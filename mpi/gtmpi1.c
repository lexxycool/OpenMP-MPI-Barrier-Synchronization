#include <stdlib.h>
#include <mpi.h>
#include <stdio.h>
#include "gtmpi.h"

static int nprocs;
static int rank;


void gtmpi_init(int num_processes){
    nprocs = num_processes;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
}

void gtmpi_barrier(){
    int parent = (rank - 1) / 2;
    int left_child = 2 * rank + 1;
    int right_child = 2 * rank + 2;

    int dummy = 1;
    MPI_Status status;

    /*-----Arrival Phase------*/

    /*Wait for left child*/
    if(left_child < nprocs) {
        MPI_Recv(&dummy, 1, MPI_INT, left_child, 0,
        MPI_COMM_WORLD, &status);
    }

     /*Wait for right child*/
    if(right_child < nprocs) {
        MPI_Recv(&dummy, 1, MPI_INT, right_child, 0,
        MPI_COMM_WORLD, &status);
    }

      /*If not root, notify parent*/
    if(rank != 0) {
        MPI_Send(&dummy, 1, MPI_INT, parent, 0, MPI_COMM_WORLD);

        /*Wait for wake-up from parent*/
        MPI_Recv(&dummy, 1, MPI_INT, parent, 1,
        MPI_COMM_WORLD, &status);

    }

      /*--------Wake up Phase----------*/
    if(left_child < nprocs) {
        MPI_Send(&dummy, 1, MPI_INT, left_child,
        1, MPI_COMM_WORLD);
    }

    if(right_child < nprocs) {
        MPI_Send(&dummy, 1, MPI_INT, right_child,
        1, MPI_COMM_WORLD);
    }  
}

void gtmpi_finalize(){

}
