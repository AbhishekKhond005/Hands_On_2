/*
========================================
Name: 1a.c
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
    printf("ITIMER_REAL triggered: SIGALRM received\n");
}

int main() {
    struct itimerval timer;

    signal(SIGALRM, handler);

    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 0;
    timer.it_interval.tv_sec = 10;
    timer.it_interval.tv_usec = 0;

    setitimer(ITIMER_REAL, &timer, NULL);
    printf("Timer set for 10 seconds (ITIMER_REAL)\n");
    while (1) pause();

    return 0;
}

