/*
========================================
Name: 7.c
Author: Abhishek Khond
Description: Write a simple program to print thread id of created three threads.
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

void* thread_function(void* arg) {
    printf("Thread created with ID: %lu\n", pthread_self());
    pthread_exit(NULL);
}

int main() {
    pthread_t tid[3];  
    int i;

    for (i = 0; i < 3; i++) {
        if (pthread_create(&tid[i], NULL, thread_function, NULL) != 0) {
            perror("Failed to create thread");
            exit(1);
        }
    }

    for (i = 0; i < 3; i++) {
        pthread_join(tid[i], NULL);
    }

    printf("Main thread finished.\n");
    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Thread created with ID: 140737349940928
Thread created with ID: 140737341548224
Thread created with ID: 140737333155520
Main thread finished.
========================================
*/