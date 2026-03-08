#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <omp.h>
#include "gtmp.h"
#include "gtmpi.h"


void hybrid_barrier() {
    /* Intra-node: all threads wait */
    gtmp_barrier();   

    /* Inter-node: only master thread participates */
    #pragma omp master
    {
        gtmpi_barrier();   
    }

    /* Release all threads in the node */
    gtmp_barrier();     

}