/*
========================================
Name: 22.c
Author: Abhishek Khond
Description: Write a program to wait for data to be written into FIFO within 10 seconds, use select
             system call with FIFO.
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/select.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define FIFO_NAME "myfifo"

int main() {
    int fd;
    char buffer[1024];
    fd_set readfds;
    struct timeval timeout;
    int ret;

    if (mkfifo(FIFO_NAME, 0666) == -1) {
        if (errno != EEXIST) {
            perror("mkfifo");
            exit(EXIT_FAILURE);
        }
    }
    fd = open(FIFO_NAME, O_RDONLY | O_NONBLOCK);
    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    timeout.tv_sec = 10;
    timeout.tv_usec = 0;

    FD_ZERO(&readfds);
    FD_SET(fd, &readfds);

    printf("Waiting for data on FIFO for 10 seconds...\n");

    ret = select(fd + 1, &readfds, NULL, NULL, &timeout);

    if (ret == -1) {
        perror("select");
        close(fd);
        exit(EXIT_FAILURE);
    } else if (ret == 0) {
        printf("Timeout! No data within 10 seconds.\n");
    } else {
        if (FD_ISSET(fd, &readfds)) {
            int n = read(fd, buffer, sizeof(buffer) - 1);
            if (n > 0) {
                buffer[n] = '\0';
                printf("Received data: %s\n", buffer);
            } else {
                printf("No data read (FIFO closed by writer).\n");
            }
        }
    }

    close(fd);
    unlink(FIFO_NAME); 
    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Waiting for data on FIFO for 10 seconds...
Timeout! No data within 10 seconds.
========================================
*/