/*
========================================
Name: 9.c
Author: Abhishek Khond
Description: Write a program to ignore a SIGINT signal then reset the default action of the SIGINT
             signal - Use signal system call.
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

int main() {
    printf("Process PID: %d\n", getpid());

    if (signal(SIGINT, SIG_IGN) == SIG_ERR) {
        perror("signal");
        exit(1);
    }
    printf("SIGINT signal is now ignored. Try pressing Ctrl+C...\n");
    sleep(10);

    if (signal(SIGINT, SIG_DFL) == SIG_ERR) {
        perror("signal");
        exit(1);
    }
    printf("\nSIGINT signal reset to default. Press Ctrl+C again to terminate.\n");
    sleep(10);

    printf("Exiting normally.\n");
    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Process PID: 7056
SIGINT signal is now ignored. Try pressing Ctrl+C...
^C
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
========================================
*/