/*
========================================
Name: 18.c
Author: Abhishek Khond
Description: Write a program to find out total number of directories on the pwd. execute ls -l | grep ^d | wc ? Use only dup2
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pipe1[2], pipe2[2];
    pid_t pid1, pid2, pid3;

    if (pipe(pipe1) == -1) {
        perror("pipe1 failed");
        exit(1);
    }

    pid1 = fork();
    if (pid1 < 0) {
        perror("fork1 failed");
        exit(1);
    }

    if (pid1 == 0) {
        dup2(pipe1[1], STDOUT_FILENO);
        close(pipe1[0]); 
        close(pipe1[1]);
        execlp("ls", "ls", "-l", NULL);
        perror("execlp ls failed");
        exit(1);
    }

    if (pipe(pipe2) == -1) {
        perror("pipe2 failed");
        exit(1);
    }

    pid2 = fork();
    if (pid2 < 0) {
        perror("fork2 failed");
        exit(1);
    }

    if (pid2 == 0) {
        dup2(pipe1[0], STDIN_FILENO);
        dup2(pipe2[1], STDOUT_FILENO);
        close(pipe1[0]);
        close(pipe1[1]);
        close(pipe2[0]);
        close(pipe2[1]);
        execlp("grep", "grep", "^d", NULL);
        perror("execlp grep failed");
        exit(1);
    }

    close(pipe1[0]);
    close(pipe1[1]);

    pid3 = fork();
    if (pid3 < 0) {
        perror("fork3 failed");
        exit(1);
    }

    if (pid3 == 0) {
        dup2(pipe2[0], STDIN_FILENO);
        close(pipe2[0]);
        close(pipe2[1]);
        execlp("wc", "wc", NULL);
        perror("execlp wc failed");
        exit(1);
    }

    close(pipe2[0]);
    close(pipe2[1]);

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    waitpid(pid3, NULL, 0);

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
      0       0       0
========================================
*/