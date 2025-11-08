/*
=================================================================================================
Name:10c.c
Author:Abhishek Khond
Description:Write a separate program using sigaction system call to catch the following signals. 
   	        a. SIGSEGV 
   	        b. SIGINT 
	        c. SIGFPE 
Date: 1 October 2025
=================================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>

void handler(int sig) {
    printf("Caught SIGFPE! Signal number = %d\n", sig);
    exit(1);
}

int main() {
    struct sigaction sa;
    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    sigaction(SIGFPE, &sa, NULL);  

    int a = 5, b = 0;
    int c = a / b;  
    printf("%d\n", c);

    return 0;
}

/*
===============================================================
Output: 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Caught SIGFPE! Signal number = 8
===============================================================
*/
