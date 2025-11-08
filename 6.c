/*
========================================
Name: 6.c
Author: Abhishek Khond
Description: Write a simple program to create three threads.
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

void* thread_function(void* arg) {
    int thread_num = *((int*)arg);
    printf("Hello from thread %d (Thread ID: %lu)\n", thread_num, pthread_self());
    sleep(1);  
    pthread_exit(NULL);  
}

int main() {
    pthread_t threads[3];  
    int thread_args[3];    
    int i;

    for (i = 0; i < 3; i++) {
        thread_args[i] = i + 1; 
        if (pthread_create(&threads[i], NULL, thread_function, &thread_args[i]) != 0) {
            perror("Failed to create thread");
            exit(1);
        }
    }

    for (i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads finished execution.\n");
    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Hello from thread 1 (Thread ID: 140737349940928)
Hello from thread 2 (Thread ID: 140737341548224)
Hello from thread 3 (Thread ID: 140737333155520)
All threads finished execution.
========================================
*/