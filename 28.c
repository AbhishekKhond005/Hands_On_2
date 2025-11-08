/*
========================================
Name: 28.c
Author: Abhishek Khond
Description: Write a program to change the exiting message queue permission. (use msqid_ds structure)
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <errno.h>

int main() {
    key_t key;
    int msqid;
    struct msqid_ds buf;

    key = ftok("msgfile", 65);  
    if (key == -1) {
        perror("ftok");
        exit(1);
    }

    msqid = msgget(key, 0666);
    if (msqid == -1) {
        perror("msgget");
        exit(1);
    }

    if (msgctl(msqid, IPC_STAT, &buf) == -1) {
        perror("msgctl - IPC_STAT");
        exit(1);
    }

    printf("Old Permissions: %o\n", buf.msg_perm.mode);

    buf.msg_perm.mode = 0666;

    if (msgctl(msqid, IPC_SET, &buf) == -1) {
        perror("msgctl - IPC_SET");
        exit(1);
    }

    printf("New Permissions set to: %o\n", buf.msg_perm.mode);

    return 0;
}

/*
===============================================================
Ouput:
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Old permissions: 0
New permissionss set to: 666
===============================================================
*/