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
        printf("Parent Process (PID = %d) is going to sleep for 15 seconds...\n", getpid());
        printf("QUICK! Open a new terminal tab and type:  ps aux | grep Z\n");
        
        // Parent sleeps, meaning it cannot call wait() to clean up the dead child
        sleep(15); 
        
        printf("\nParent Process woke up and is exiting. The Zombie is now gone!\n");
    } 
    else {
        // CHILD PROCESS
        printf("Child Process (PID = %d) is exiting immediately!\n", getpid());
        exit(0); // Child dies instantly and becomes a Zombie
    }

    return 0;
}
