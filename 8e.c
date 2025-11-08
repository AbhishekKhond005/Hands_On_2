/*
========================================
Name: 8e.c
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
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("Caught signal: SIGALRM (from setitimer) (%d)\n", sig);
}

int main() {
    signal(SIGALRM, handler);

    struct itimerval timer;
    timer.it_value.tv_sec = 2;     
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 2;   
    timer.it_interval.tv_usec = 0;

    setitimer(ITIMER_REAL, &timer, NULL);

    while (1) {
        pause();
    }
    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Caught signal: SIGALRM (from setitimer) (14)
Caught signal: SIGALRM (from setitimer) (14)
Caught signal: SIGALRM (from setitimer) (14)
========================================
*/
