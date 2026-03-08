#include <omp.h>
#include "gtmp.h"

#define MAX_THREADS 128

static int nthreads;

/*Tree structure*/
static int parent[MAX_THREADS];
static int left_child[MAX_THREADS];
static int right_child[MAX_THREADS];

/*Synchronization variables*/
static volatile int child_arrived[MAX_THREADS];
static volatile int wake_up[MAX_THREADS];
static int local_sense[MAX_THREADS];


void gtmp_init(int num_threads){

    nthreads = num_threads;

    for(int i = 0; i < nthreads; i++) {
        parent[i] = (i == 0) ? -1 : (i - 1) / 2;

        left_child[i] = (2 * i + 1 < nthreads) ? 2 * i + 1 : -1;
        right_child[i] = (2 * i + 2 < nthreads) ? 2 * i + 2 : -1;

        child_arrived[i] = 0;
        wake_up[i] = 0;
        local_sense[i] = 0;
    }
}

void gtmp_barrier(){
    int id = omp_get_thread_num();

    local_sense[id] = !local_sense[id];
    int my_sense = local_sense[id];

    /*----------Arrival phase------------*/

    /*Wait for children*/

    while(child_arrived[id] < (left_child[id] != -1) + (right_child[id] != -1)) {
        #pragma omp flush
    }

    child_arrived[id] = 0;

    /*signal Parent*/
    if(parent[id] != -1) {
        #pragma omp atomic
        child_arrived[parent[id]]++;

        while(wake_up[id] != my_sense) {
            #pragma omp flush
        }

    }

    /*--------------Wakeup phase--------------------*/

    if(left_child[id] != -1) {
        wake_up[left_child[id]] = my_sense;
    }

    if(right_child[id] != -1) {
        wake_up[right_child[id]] = my_sense;
    }

    #pragma omp flush

}

void gtmp_finalize(){

}

