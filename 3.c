/*
========================================
Name: 3.c
Author: Abhishek Khond
Description: Write a program to set (any one) system resource limit. Use setrlimit system call.
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <unistd.h>

int main() {
    struct rlimit limit;

    if (getrlimit(RLIMIT_NOFILE, &limit) == -1) {
        perror("getrlimit");
        exit(1);
    }

    printf("Current limits:\n");
    printf("Soft limit = %ld\n", (long)limit.rlim_cur);
    printf("Hard limit = %ld\n", (long)limit.rlim_max);

    limit.rlim_cur = 512;  
    // limit.rlim_max = 1024;

    if (setrlimit(RLIMIT_NOFILE, &limit) == -1) {
        perror("setrlimit");
        exit(1);
    }

    if (getrlimit(RLIMIT_NOFILE, &limit) == -1) {
        perror("getrlimit");
        exit(1);
    }

    printf("\nNew limits after setrlimit:\n");
    printf("Soft limit = %ld\n", (long)limit.rlim_cur);
    printf("Hard limit = %ld\n", (long)limit.rlim_max);

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Current limits:
Soft limit = 1048576
Hard limit = 1048576

New limits after setrlimit:
Soft limit = 512
Hard limit = 1048576
========================================
*/
