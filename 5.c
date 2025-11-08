/*
========================================
Name: 5.c
Author: Abhishek Khond
Description: Write a program to print the system limitation of
             a. maximum length of the arguments to the exec family of functions.
             b. maximum number of simultaneous process per user id.
             c. number of clock ticks (jiffy) per second.
             d. maximum number of open files
             e. size of a page
             f. total number of pages in the physical memory
             g. number of currently available pages in the physical memory
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <unistd.h>
#include <errno.h>

int main() {
    long val;

    val = sysconf(_SC_ARG_MAX);
    if (val == -1) perror("sysconf(_SC_ARG_MAX)");
    else printf("Maximum length of arguments to exec functions: %ld\n", val);

    val = sysconf(_SC_CHILD_MAX);
    if (val == -1) perror("sysconf(_SC_CHILD_MAX)");
    else printf("Maximum simultaneous processes per user id: %ld\n", val);

    val = sysconf(_SC_CLK_TCK);
    if (val == -1) perror("sysconf(_SC_CLK_TCK)");
    else printf("Number of clock ticks per second: %ld\n", val);

    val = sysconf(_SC_OPEN_MAX);
    if (val == -1) perror("sysconf(_SC_OPEN_MAX)");
    else printf("Maximum number of open files: %ld\n", val);

    val = sysconf(_SC_PAGESIZE);
    if (val == -1) perror("sysconf(_SC_PAGESIZE)");
    else printf("Page size: %ld bytes\n", val);

    val = sysconf(_SC_PHYS_PAGES);
    if (val == -1) perror("sysconf(_SC_PHYS_PAGES)");
    else printf("Total number of pages in physical memory: %ld\n", val);

    val = sysconf(_SC_AVPHYS_PAGES);
    if (val == -1) perror("sysconf(_SC_AVPHYS_PAGES)");
    else printf("Currently available pages in physical memory: %ld\n", val);

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Maximum length of arguments to exec functions: 2097152
Maximum simultaneous processes per user id: 30095
Number of clock ticks per second: 100
Maximum number of open files: 1048576
Page size: 4096 bytes
Total number of pages in physical memory: 1978646
Currently available pages in physical memory: 570763
========================================
*/