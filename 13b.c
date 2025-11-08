/*
========================================
Name: 13b.c
Author: Abhishek Khond
Description: Write two programs: first program is waiting to catch SIGSTOP signal, the second program
             will send the signal (using kill system call). Find out whether the first program is able to catch
             the signal or not.
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sched.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <pid>\n", argv[0]);
        exit(1);
    }

    pid_t pid = atoi(argv[1]);

    if (kill(pid, SIGSTOP) == -1) {
        perror("kill");
    } else {
        printf("Sent SIGSTOP to process %d\n", pid);
    }

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Usage: /home/abhishek/SEM1/SYSTEM SOFTWARE/HANDS ON 2/Task 13/13b <pid>
========================================
*/
