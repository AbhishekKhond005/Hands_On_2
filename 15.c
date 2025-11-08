/*
========================================
Name: 15.c
Author: Abhishek Khond
Description: Write a simple program to send some data from parent to the child process.
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sched.h>

int main() {
    int fd[2];
    pid_t pid;
    char write_msg[] = "Hello Child, this is Parent!";
    char read_msg[100];

    if (pipe(fd) == -1) {
        perror("pipe failed");
        exit(1);
    }

    pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    if (pid > 0) {
        close(fd[0]);  
        write(fd[1], write_msg, strlen(write_msg) + 1);
        close(fd[1]); 
    } else {
        close(fd[1]);  
        read(fd[0], read_msg, sizeof(read_msg));
        printf("Child received: %s\n", read_msg);
        close(fd[0]);
    }

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Child received: Hello Child, this is Parent!
========================================
*/