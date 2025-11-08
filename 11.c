
/*
========================================
Name: 11.c
Author: Abhishek Khond
Description: Write a program to ignore a SIGINT signal then reset the default action of the SIGINT signal -
             use sigaction system call.
Date: 01 October 2025
========================================
*/

#define _POSIX_C_SOURCE 200809L 

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int main() {
    struct sigaction sa;

    sa.sa_handler = SIG_IGN;    
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    printf("SIGINT is now ignored. Try pressing Ctrl+C...\n");
    sleep(5); 

    sa.sa_handler = SIG_DFL;    
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    printf("SIGINT reset to default. Now Ctrl+C will terminate the program.\n");

    while (1) {
        printf("Running... Press Ctrl+C\n");
        sleep(2);
    }

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
SIGINT is now ignored. Try pressing Ctrl+C...
SIGINT reset to default. Now Ctrl+C will terminate the program.
Running... Press Ctrl+C
^C
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
========================================
*/