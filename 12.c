/*
========================================
Name: 12.c
Author: Abhishek Khond
Description: Write a program to create an orphan process. Use kill system call to send SIGKILL signal to
             the parent process from the child process.
Date: 01 October 2025
========================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

int main() {
    pid_t pid;

    pid = fork();  

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {  
        
        printf("Child: My PID = %d, Parent PID = %d\n", getpid(), getppid());

        
        if (kill(getppid(), SIGKILL) == 0) {
            printf("Child: Sent SIGKILL to parent (PID = %d)\n", getppid());
        } else {
            perror("Child: Failed to kill parent");
        }

        
        sleep(3);
        printf("Child: Now my new Parent PID = %d (should be init/systemd)\n", getppid());

        while (1) {
            printf("Child: Still running... (Orphan process)\n");
            sleep(2);
        }
    }
    else {  
        
        printf("Parent: My PID = %d, Child PID = %d\n", getpid(), pid);
        while (1) {
            sleep(1);  
        }
    }

    return 0;
}

/*
========================================
Output - 
abhishek@abhis-rog:~/SEM1/SYSTEM SOFTWARE/HANDS ON 2$
Child: My PID = 7550, Parent PID = 7531
Child: Sent SIGKILL to parent (PID = 7531)

Child: Still running... (Orphan process)
Child: Still running... (Orphan process)
Child: Still running... (Orphan process)
========================================
*/