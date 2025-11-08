/*
========================================
Name: 17.c
Author: Abhishek Khond
Description: Write a program to execute ls -l | wc.
             a. use dup
             b. use dup2
             c. use fcntl
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    pid_t pid;

    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) { 
        close(fd[0]); 
        dup(fd[1]);   
        close(fd[1]);
        execlp("ls", "ls", "-l", NULL);
        perror("execlp");
        exit(1);
    } else { 
        close(fd[1]); 
        dup(fd[0]);   
        close(fd[0]);
        execlp("wc", "wc", NULL);
        perror("execlp");
        wait(NULL);
    }

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
total 24
-rwxrwxr-x 1 abhishek abhishek 18192 Oct  1 11:43 17
-rw-rw-r-- 1 abhishek abhishek  1240 Oct  1 11:42 17.c
========================================
*/