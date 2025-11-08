/*
========================================
Name: 32d.c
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
#include <sys/ipc.h>
#include <sys/sem.h>

#define SEM_KEY 1234  

int main() {
    int semid = semget(SEM_KEY, 1, 0666);
    if (semid == -1) {
        perror("semget");
        return 1;
    }
    if (semctl(semid, 0, IPC_RMID) == -1) {
        perror("semctl(IPC_RMID)");
        return 1;
    }
    printf("Semaphore removed successfully.\n");
    return 0;
}

/*
==============================================================
Output: 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Semaphore removed successfully.
==============================================================
*/

