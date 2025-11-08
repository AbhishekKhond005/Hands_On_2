/*
========================================
Name: 13a.c
Author: Abhishek Khond
Description: Write two programs: first program is waiting to catch SIGSTOP signal, the second program
             will send the signal (using kill system call). Find out whether the first program is able to catch
             the signal or not.
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal %d\n", sig);
}

int main() {
    printf("Receiver PID: %d\n", getpid());

    if (signal(SIGSTOP, handler) == SIG_ERR) {
        perror("signal");
    }

    while (1) {
        pause(); 
    }

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Receiver PID: 7968
signal: Invalid argument
========================================
*/