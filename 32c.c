/*
========================================
Name: 32c.c
Author: Abhishek Khond
Description: Write a program to implement semaphore to protect any critical section.
             a. rewrite the ticket number creation program using semaphore
             b. protect shared memory from concurrent write access
             c. protect multiple pseudo resources ( may be two) using counting semaphore
             d. remove the created semaphore
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/sem.h>

#define SEM_KEY 9999

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

void sem_wait(int semid) {
    struct sembuf sb = {0, -1, 0};
    semop(semid, &sb, 1);
}

void sem_signal(int semid) {
    struct sembuf sb = {0, 1, 0};
    semop(semid, &sb, 1);
}

int main() {
    int semid = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    union semun arg;
    arg.val = 2; 
    semctl(semid, 0, SETVAL, arg);

    printf("Process %d waiting for resource...\n", getpid());
    sem_wait(semid);
    printf("Process %d got resource!\n", getpid());
    sleep(3);
    printf("Process %d releasing resource.\n", getpid());
    sem_signal(semid);

    return 0;
}

/*
==============================================================
Output: 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Process 5532 waiting for resource...
Process 5532 got resource!
Process 5532 releasing resource.
==============================================================
*/


