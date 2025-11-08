/*
========================================
Name: 32a.c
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
#include <sys/types.h>

#define SEM_KEY 1234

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
    int semid;
    union semun arg;

    semid = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    arg.val = 1;
    semctl(semid, 0, SETVAL, arg);

    int ticket = 0;
    for (int i = 0; i < 5; i++) {
        sem_wait(semid);
        ticket++;
        printf("Issued Ticket: %d\n", ticket);
        sem_signal(semid);
        sleep(1);
    }

    return 0;
}

/*
==============================================================
Output: 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Issued Ticket: 1
Issued Ticket: 2
Issued Ticket: 3
Issued Ticket: 4
Issued Ticket: 5
==============================================================
*/