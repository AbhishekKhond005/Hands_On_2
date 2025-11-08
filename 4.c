/*
========================================
Name: 4.c
Author: Abhishek Khond
Description: Write a program to measure how much time is taken to execute 100 getppid ( )
             system call. Use time stamp counter
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <unistd.h>
#include <x86intrin.h> 

int main() {
    unsigned long long start, end;
    int i;

    start = __rdtsc();

    for(i = 0; i < 100; i++) {
        getppid();
    }

    end = __rdtsc();

    printf("CPU cycles taken for 100 getppid() calls: %llu\n", (end - start));
    printf("Average cycles per call: %llu\n", (end - start) / 100);

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
CPU cycles taken for 100 getppid() calls: 58166
Average cycles per call: 581
========================================
*/