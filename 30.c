/*
========================================
Name: 30.c
Author: Abhishek Khond
Description: Write a program to create a shared memory.
             a. write some data to the shared memory
             b. attach with O_RDONLY and check whether you are able to overwrite.
             c. detach the shared memory
             d. remove the shared memory
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>

#define SHM_SIZE 1024  

int main() {
    key_t key;
    int shmid;
    char *data;

    key = ftok("shmfile", 65);
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    shmid = shmget(key, SHM_SIZE, 0666 | IPC_CREAT);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }
    printf("Shared memory created with id: %d\n", shmid);

    data = (char *)shmat(shmid, NULL, 0);
    if (data == (char *)(-1)) {
        perror("shmat");
        exit(1);
    }
    printf("Writing to shared memory...\n");
    strcpy(data, "Hello from Shared Memory!");
    printf("Data written: %s\n", data);

    if (shmdt(data) == -1) {
        perror("shmdt");
        exit(1);
    }

    data = (char *)shmat(shmid, NULL, SHM_RDONLY);
    if (data == (char *)(-1)) {
        perror("shmat (SHM_RDONLY)");
        exit(1);
    }
    printf("Reading from shared memory (SHM_RDONLY): %s\n", data);

    printf("Trying to overwrite...\n");

    if (shmdt(data) == -1) {
        perror("shmdt");
        exit(1);
    }

    if (shmctl(shmid, IPC_RMID, NULL) == -1) {
        perror("shmctl");
        exit(1);
    }
    printf("Shared memory removed successfully.\n");

    return 0;
}

/*
==============================================================
Output: 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Shared memory created with id: 65538
Writing to shared memory...
Data written: Hello from Shared Memory!
Reading from shared memory (SHM_RDONLY): Hello from Shared Memory!
Trying to overwrite...
Segmentation fault (core dumped)
==============================================================
*/

