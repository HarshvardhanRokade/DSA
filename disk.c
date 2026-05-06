#include <stdio.h>
#include <stdlib.h>

void FCFS() {
    int request[50], n, head, i;
    int total_seek = 0;
    
    printf("\n--- FCFS Disk Scheduling ---\n");
    printf("Enter number of disk requests: ");
    scanf("%d", &n);
    
    printf("Enter disk request queue:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &request[i]);
    }
        
    printf("Enter initial head position: ");
    scanf("%d", &head);
    
    printf("\nFCFS Seek Sequence:\n");
    for(i = 0; i < n; i++) {
        int distance = abs(request[i] - head);
        total_seek += distance;
        head = request[i];
        printf("Move to %d\n", request[i]);
    }
    
    printf("Total Seek Time = %d\n", total_seek);
}

void SSTF() {
    int request[50], visited[50];
    int n, head, i, j, min, index;
    int total_seek = 0;
    
    printf("\n--- SSTF Disk Scheduling ---\n");
    printf("Enter number of disk requests: ");
    scanf("%d", &n);
    
    printf("Enter disk request queue:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &request[i]);
        visited[i] = 0; // Initialize visited array to 0
    }
    
    printf("Enter initial head position: ");
    scanf("%d", &head);
    
    printf("\nSSTF Seek Sequence:\n");
    for(i = 0; i < n; i++) {
        min = 9999;
        index = -1; // Reset index for safety
        
        for(j = 0; j < n; j++) {
            if(visited[j] == 0) {
                int distance = abs(request[j] - head);
                if(distance < min) {
                    min = distance;
                    index = j;
                }
            }
        }
        
        visited[index] = 1; 
        total_seek += min;
        head = request[index]; 
        printf("Move to %d\n", head);
    }
    
    printf("Total Seek Time = %d\n", total_seek);
}

int main() {
    int choice;
    
    while(1) {
        printf("\n=============================\n");
        printf("   Disk Scheduling Algorithms  \n");
        printf("=============================\n");
        printf("1. FCFS\n");
        printf("2. SSTF\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if(choice == 1) {
            FCFS();
        } 
        else if(choice == 2) {
            SSTF();
        } 
        else if(choice == 3) {
            printf("Exiting...\n");
            break;
        } 
        else {
            printf("Invalid choice! Please enter 1, 2, or 3.\n");
        }
    }
    
    return 0;
}
