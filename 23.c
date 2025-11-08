/*
========================================
Name: 23.c
Author: Abhishek Khond
Description: Write a program to print the maximum number of files can be opened within a process and
             size of a pipe (circular buffer).
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <sys/resource.h>
#include <unistd.h>
#include <fcntl.h>
#include <linux/fcntl.h>

int main(void) {
    struct rlimit rl;
    if (getrlimit(RLIMIT_NOFILE, &rl) == 0) {
        printf("max open files (RLIMIT_NOFILE): soft=%llu hard=%llu\n",
               (unsigned long long)rl.rlim_cur,
               (unsigned long long)rl.rlim_max);
    } else {
        perror("getrlimit");
    }

    int p[2];
    if (pipe(p) == -1) {
        perror("pipe");
        return 1;
    }

    long pipe_size = fcntl(p[0], F_GETPIPE_SZ);
    if (pipe_size == -1) {
        perror("fcntl(F_GETPIPE_SZ)");
    } else {
        printf("pipe buffer size: %ld bytes\n", pipe_size);
    }

    close(p[0]); close(p[1]);
    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
max open files (RLIMIT_NOFILE): soft=1024 hard=10240
pipe buffer size: 65536 bytes
========================================
*/