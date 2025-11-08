/*
========================================
Name: 20a.c
Author: Abhishek Khond
Description: Write two programs so that both can communicate by FIFO -Use one way communication
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int fd;
    char *fifo = "myfifo";
    char buffer[100];

    fd = open(fifo, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    read(fd, buffer, sizeof(buffer));
    printf("Reader: Received message: %s\n", buffer);

    close(fd);
    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Reader: Received message: Hello from writer!
========================================
*/