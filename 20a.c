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
    char message[] = "Hello from writer!";

    fd = open(fifo, O_WRONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    write(fd, message, sizeof(message));
    printf("Writer: Sent message: %s\n", message);

    close(fd);
    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Writer: Sent message: Hello from writer!
========================================
*/