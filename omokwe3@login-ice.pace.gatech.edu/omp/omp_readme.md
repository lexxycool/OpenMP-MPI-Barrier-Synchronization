
### Centralized Counter Spin Barrier
- This is a reusable synchronization mechanism for multiple threads.
- Each thread toggles a local sense and atomically increments a shared counter when it reaches the barrier. The last thread to arrive resets the counter and flips a global sense variable, which releases all the other threads that are spinning and waiting for the new sense.
- Sense-reversing ensures that the barrier works correctly across mutliple rounds, while spin loops with #pragma omp flush guarantee that memory updates are visible to all threads.
- This barrier is simple to implement and effective for small to moderate thread counts.

### features
- global_sense - is a small release flag. When the last thread arrives, it flips this to release every other threads.
- local_sense[id] - Each thread keeps its own private "phase" level. This makes the barrier reusable.
- count - Tracks how many threads have arrive at the barrier.
- nthreads - Total number of participating threads.

### pseudocode
    Shared Variables:
        count = 0                       //no of threads that have arrived
        global_sense = 0                // release signal
        local_sense[thread_id]          // thread's expected sense

    Barrier Initialization:
        for each thread i:
            local_sense[i] = 0
        count = 0
        global_sense = 0

    Barrier Function (for thread i):
        local_sense[i] = NOT local_sense[i]     //toggle sense
        my_sense = local_sense[i]

        //Atomic increment to record arrival
        postition = atomic_increment(count)

        if position == Total_Threads:           //last thread arrived
            count = 0                          //reset for next barrier
            global_sense = my_sense           // release all threads
        else:
            //spin until last thread releases
            while global_sense != my_sense:
                flush memory                   //to see updates
            

        //thread exits barrier    

