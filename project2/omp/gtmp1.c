#include <omp.h>
#include "gtmp.h"

static int nthreads;
static volatile int count;
static volatile int global_sense;
static int local_sense[128];

void gtmp_init(int num_threads){
    nthreads = num_threads;
    count = 0;
    global_sense = 0;

    for(int i = 0; i < nthreads; i++) {
        local_sense[i] = 0;
    }
}

void gtmp_barrier(){
    int id = omp_get_thread_num();
    local_sense[id] = !local_sense[id];
    int my_sense = local_sense[id];

    int position;

    #pragma omp atomic capture
    position = ++count;

    if(position == nthreads) {
        count = 0;
        global_sense = my_sense;
        #pragma omp flush
    } else {
        while(global_sense != my_sense) {
            #pragma omp flush
        }
    }

}

void gtmp_finalize(){

}

