/*
========================================
Name: 8a.c
Author: Abhishek Khond
Description: 8. Write a separate program using signal system call to catch the following signals.
             a. SIGSEGV
             b. SIGINT
             c. SIGFPE
             d. SIGALRM (use alarm system call)
             e. SIGALRM (use setitimer system call)
             f. SIGVTALRM (use setitimer system call)
             g. SIGPROF (use setitimer system call)
Date: 01 October 2025
========================================
*/

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal: SIGSEGV (%d)\n", sig);
    exit(1);
}

int main() {
    signal(SIGSEGV, handler);

    int *ptr = NULL;
    *ptr = 10; 

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Caught signal: SIGSEGV (11)
========================================
*/