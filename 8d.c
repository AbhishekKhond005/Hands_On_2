/*
========================================
Name: 8d.c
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
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal: SIGALRM (%d)\n", sig);
}

int main() {
    signal(SIGALRM, handler);

    alarm(3);  
    printf("Waiting for SIGALRM...\n");

    pause(); 
    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Waiting for SIGALRM...
Caught signal: SIGALRM (14)
========================================
*/