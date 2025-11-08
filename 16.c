/*
========================================
Name: 16.c
Author: Abhishek Khond
Description: Write a program to send and receive data from parent to child vice versa. Use two way
             communication.
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sched.h>

int main() {
    int pipe1[2], pipe2[2];
    pid_t pid;
    char parent_msg[] = "Hello Child, this is Parent!";
    char child_msg[] = "Hello Parent, this is Child!";
    char buffer[100];

    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("pipe failed");
        exit(1);
    }

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid > 0) {
        close(pipe1[0]); 
        close(pipe2[1]); 

        write(pipe1[1], parent_msg, strlen(parent_msg) + 1);
        printf("Parent sent: %s\n", parent_msg);

        read(pipe2[0], buffer, sizeof(buffer));
        printf("Parent received: %s\n", buffer);

        close(pipe1[1]);
        close(pipe2[0]);
    }
    else {
        close(pipe1[1]); 
        close(pipe2[0]); 

        read(pipe1[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);

        write(pipe2[1], child_msg, strlen(child_msg) + 1);
        printf("Child sent: %s\n", child_msg);

        close(pipe1[0]);
        close(pipe2[1]);
    }

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Parent sent: Hello Child, this is Parent!
Child received: Hello Child, this is Parent!
Parent received: Hello Parent, this is Child!
Child sent: Hello Parent, this is Child!
========================================
*/