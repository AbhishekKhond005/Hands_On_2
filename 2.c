/*
========================================
Name: 2.c
Author: Abhishek Khond
Description: Write a program to print the system resource limits. Use getrlimit system call.
Date: 01 October 2025
========================================
*/


#include <stdio.h>      
#include <sys/resource.h> 
#include <stdlib.h>     

void print_limit(int resource, const char *name) {
    struct rlimit limit;

    if (getrlimit(resource, &limit) == 0) {
        printf("%-20s : Soft = ", name);
        if (limit.rlim_cur == RLIM_INFINITY)
            printf("Unlimited");
        else
            printf("%ld", (long)limit.rlim_cur);

        printf(", Hard = ");
        if (limit.rlim_max == RLIM_INFINITY)
            printf("Unlimited\n");
        else
            printf("%ld\n", (long)limit.rlim_max);
    } else {
        perror("getrlimit");
        exit(EXIT_FAILURE);
    }
}

int main() {
    printf("=== System Resource Limits ===\n");

    print_limit(RLIMIT_CPU, "CPU time (seconds)");
    print_limit(RLIMIT_FSIZE, "File size (bytes)");
    print_limit(RLIMIT_DATA, "Data seg size (bytes)");
    print_limit(RLIMIT_STACK, "Stack size (bytes)");
    print_limit(RLIMIT_CORE, "Core file size (bytes)");
    print_limit(RLIMIT_NOFILE, "Open files");
    print_limit(RLIMIT_AS, "Address space (bytes)");

#ifdef RLIMIT_NPROC
    print_limit(RLIMIT_NPROC, "Max processes");
#endif
#ifdef RLIMIT_MEMLOCK
    print_limit(RLIMIT_MEMLOCK, "Locked memory (bytes)");
#endif

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
=== System Resource Limits ===
CPU time (seconds)   : Soft = Unlimited, Hard = Unlimited
File size (bytes)    : Soft = Unlimited, Hard = Unlimited
Data seg size (bytes) : Soft = Unlimited, Hard = Unlimited
Stack size (bytes)   : Soft = 8388608, Hard = Unlimited
Core file size (bytes) : Soft = 0, Hard = Unlimited
Open files           : Soft = 1048576, Hard = 1048576
Address space (bytes) : Soft = Unlimited, Hard = Unlimited
Max processes        : Soft = 30095, Hard = 30095
Locked memory (bytes) : Soft = 1013063680, Hard = 1013063680
========================================
*/