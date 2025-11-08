/*
========================================
Name: 29.c
Author: Abhishek Khond
Description: Write a program to remove the message queue.
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>

int main() {
    key_t key;
    int msqid;

    key = ftok("queuefile", 65);  
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    msqid = msgget(key, 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    if (msgctl(msqid, IPC_RMID, NULL) == -1) {
        perror("msgctl");
        exit(1);
    }

    printf("Message queue (id=%d) removed successfully.\n", msqid);
    return 0;
}

/*
==============================================================
Output: 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Message queue (id=1932) removed successfully. 
==============================================================
*/