/*
========================================
Name: 21b.c
Author: Abhishek Khond
Description: Write two programs so that both can communicate by FIFO -Use two way communication
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>

#define FIFO1 "fifo1"
#define FIFO2 "fifo2"

int main() {
    int fd1, fd2;
    char buf[100];

    printf("Program2 started. Waiting for messages...\n");

    while (1) {
        fd1 = open(FIFO1, O_RDONLY);
        read(fd1, buf, sizeof(buf));
        printf("P1: %s", buf);
        close(fd1);

        fd2 = open(FIFO2, O_WRONLY);
        printf("You (P2): ");
        fgets(buf, sizeof(buf), stdin);
        write(fd2, buf, strlen(buf)+1);
        close(fd2);
    }

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Program1 started. Type messages...
This is a message.
You (P1): P2: Receieved Message
========================================
*/

