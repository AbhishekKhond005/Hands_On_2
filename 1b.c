/*
========================================
Name: 1b.c
Author: Abhishek Khond
Description: Write a separate program (for each time domain) to set a interval timer in 10sec and 10micro second
             a. ITIMER_REAL
             b. ITIMER_VIRTUAL
             c. ITIMER_PROF 
Date: 
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int signum) {
    printf("ITIMER_VIRTUAL triggered: SIGVTALRM received\n");
}

int main() {
    struct itimerval timer;

    signal(SIGVTALRM, handler);

    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 10;
    timer.it_interval.tv_usec = 0;

    setitimer(ITIMER_VIRTUAL, &timer, NULL);
    printf("Timer set for 10 seconds (ITIMER_VIRTUAL)\n");

    while (1) { }
    
    return 0;
}

