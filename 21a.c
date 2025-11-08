/*
========================================
Name: 21a.c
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

    mkfifo(FIFO1, 0666);
    mkfifo(FIFO2, 0666);

    printf("Program1 started. Type messages...\n");

    while (1) {
        fd1 = open(FIFO1, O_WRONLY);
        printf("You (P1): ");
        fgets(buf, sizeof(buf), stdin);
        write(fd1, buf, strlen(buf)+1);
        close(fd1);

        fd2 = open(FIFO2, O_RDONLY);
        read(fd2, buf, sizeof(buf));
        printf("P2: %s", buf);
        close(fd2);
    }

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Program2 started. Waiting for messages...
P1: This is a message.
You (P2): Receieved Message
========================================
*/