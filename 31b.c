/*
========================================
Name: 31b.c
Author: Abhishek Khond
Description: Write a program to create a semaphore and initialize value to the semaphore.
             a. create a binary semaphore
             b. create a counting semaphore
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <errno.h>

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

int main() {
    key_t key;
    int semid;
    union semun arg;

    key = ftok("count_sem", 75);
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    semid = semget(key, 1, 0666 | IPC_CREAT);
    if (semid == -1) {
        perror("semget");
        exit(1);
    }

    arg.val = 5;
    if (semctl(semid, 0, SETVAL, arg) == -1) {
        perror("semctl");
        exit(1);
    }

    printf("Counting semaphore created with ID = %d and initialized to 5\n", semid);

    return 0;
}

/*
==============================================================
Output: 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Counting semaphore created with ID = 65540 and initialized to 5
==============================================================
*/
