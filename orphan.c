#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    pid_t pid;

    // Create a child process
    pid = fork();

    if (pid < 0) {
        printf("Fork failed!\n");
        return 1;
    }

    if (pid > 0) {
        // PARENT PROCESS
        printf("Parent Process (PID = %d) is exiting now.\n", getpid());
        exit(0); // Parent dies immediately
    } 
    else {
        // CHILD PROCESS
        // Sleep for 5 seconds to guarantee the parent is dead before continuing
        sleep(5); 

        printf("\n--- Background Orphan Child --- \n");
        printf("Child Process is still running!\n");
        printf("Child PID = %d\n", getpid());
        printf("New Adopted Parent PID = %d\n", getppid()); // This will be 1 (or systemd)
        printf("-------------------------------\n");
    }

    return 0;
}
