/*
========================================
Name: 32b.c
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
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <unistd.h>

#define SHM_KEY 5678
#define SEM_KEY 5679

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
    int shmid = shmget(SHM_KEY, 1024, IPC_CREAT | 0666);
    char *data = (char *)shmat(shmid, NULL, 0);

    int semid = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    union semun arg; arg.val = 1;
    semctl(semid, 0, SETVAL, arg);

    for (int i = 0; i < 3; i++) {
        sem_wait(semid);
        sprintf(data, "Writer PID %d wrote message %d", getpid(), i+1);
        printf("Written: %s\n", data);
        sem_signal(semid);
        sleep(1);
    }

    shmdt(data);
    return 0;
}
