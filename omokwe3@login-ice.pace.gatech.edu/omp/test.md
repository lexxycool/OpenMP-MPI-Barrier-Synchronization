
printf("Starting barrier test with %d threads, %d iterations\n", num_threads, num_iter);

#pragma omp parallel shared(num_threads)
   {
     int i;
     int id = omp_get_thread_num();
     printf("Thread %d: Starting\n", id);
     sleep(1);
     for(i = 0; i < num_iter; i++){
       printf("Thread %d: Before barrier %d\n", id, i);
       gtmp_barrier();
       printf("Thread %d: After barrier %d\n", id, i);
       sleep(1);
     }
     printf("Thread %d: Done\n", id);
   }

printf("Barrier test completed successfully!\n");

   gtmp_finalize();

   return 0;
}


Starting barrier test with 6 threads, 10 iterations
$ ./mp1 3
Starting barrier test with 3 threads, 10 iterations
Thread 0: Starting
Thread 1: Starting
Thread 2: Starting
Thread 2: Before barrier 0
Thread 0: Before barrier 0
Thread 1: Before barrier 0
Thread 1: After barrier 0
Thread 2: After barrier 0
Thread 0: After barrier 0
Thread 0: Before barrier 1
Thread 2: Before barrier 1
Thread 1: Before barrier 1
Thread 1: After barrier 1
Thread 2: After barrier 1
Thread 0: After barrier 1
Thread 2: Before barrier 2
Thread 1: Before barrier 2
Thread 0: Before barrier 2
Thread 0: After barrier 2
Thread 2: After barrier 2
Thread 1: After barrier 2
Thread 2: Before barrier 3
Thread 1: Before barrier 3
Thread 0: Before barrier 3
Thread 0: After barrier 3
Thread 1: After barrier 3
Thread 2: After barrier 3
Thread 2: Before barrier 4
Thread 0: Before barrier 4
Thread 1: Before barrier 4
Thread 1: After barrier 4
Thread 0: After barrier 4
Thread 2: After barrier 4
Thread 2: Before barrier 5
Thread 1: Before barrier 5
Thread 0: Before barrier 5
Thread 0: After barrier 5
Thread 1: After barrier 5
Thread 2: After barrier 5
Thread 2: Before barrier 6
Thread 1: Before barrier 6
Thread 0: Before barrier 6
Thread 0: After barrier 6
Thread 2: After barrier 6
Thread 1: After barrier 6
Thread 1: Before barrier 7
Thread 0: Before barrier 7
Thread 2: Before barrier 7
Thread 2: After barrier 7
Thread 0: After barrier 7
Thread 1: After barrier 7
Thread 0: Before barrier 8
Thread 1: Before barrier 8
Thread 2: Before barrier 8
Thread 2: After barrier 8
Thread 1: After barrier 8
Thread 0: After barrier 8
Thread 0: Before barrier 9
Thread 1: Before barrier 9
Thread 2: Before barrier 9
Thread 2: After barrier 9
Thread 0: After barrier 9
Thread 1: After barrier 9
Thread 0: Done
Thread 2: Done
Thread 1: Done
Barrier test completed successfully!