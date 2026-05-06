#include <stdio.h>

void FIFO() {
    int pages[50], frames[10], n, f, i, j, flag, faults = 0;
    int index = 0;

    printf("\n--- FIFO Page Replacement ---\n");
    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter page reference string:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &f);

    for(i = 0; i < f; i++) {
        frames[i] = -1;
    }

    printf("\nFIFO Page Replacement Steps:\n");
    for(i = 0; i < n; i++) {
        flag = 0;
        
        // Check if page is already in a frame (Hit)
        for(j = 0; j < f; j++) {
            if(frames[j] == pages[i]) {
                flag = 1;
                break;
            }
        }

        // If page is not in frame (Miss / Fault)
        if(flag == 0) {
            frames[index] = pages[i];
            index = (index + 1) % f; // Circular queue for FIFO
            faults++;
        }

        // Print current frames
        for(j = 0; j < f; j++) {
            if (frames[j] != -1)
                printf("%d ", frames[j]);
            else
                printf("- ");
        }
        printf("\n");
    }

    printf("Total Page Faults = %d\n", faults);
}

void LRU() {
    int pages[50], frames[10], time[10];
    int n, f, i, j, pos, faults = 0, counter = 0, flag, empty_found;

    printf("\n--- LRU Page Replacement ---\n");
    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter page reference string:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &f);

    for(i = 0; i < f; i++) {
        frames[i] = -1;
    }

    printf("\nLRU Page Replacement Steps:\n");
    for(i = 0; i < n; i++) {
        flag = 0;
        
        // Check if page is already in a frame (Hit)
        for(j = 0; j < f; j++) {
            if(frames[j] == pages[i]) {
                counter++;
                time[j] = counter; // Update time since it was recently used
                flag = 1;
                break;
            }
        }

        // If page is not in frame (Miss / Fault)
        if(flag == 0) {
            empty_found = 0;
            
            // First try to find an empty frame
            for(j = 0; j < f; j++) {
                if(frames[j] == -1) {
                    frames[j] = pages[i];
                    counter++;
                    time[j] = counter;
                    faults++;
                    empty_found = 1;
                    break;
                }
            }
            
            // If no empty frame, replace the Least Recently Used
            if(empty_found == 0) {
                pos = 0;
                for(j = 1; j < f; j++) {
                    if(time[j] < time[pos]) {
                        pos = j;
                    }
                }
                frames[pos] = pages[i];
                counter++;
                time[pos] = counter;
                faults++;
            }
        }

        // Print current frames
        for(j = 0; j < f; j++) {
            if (frames[j] != -1)
                printf("%d ", frames[j]);
            else
                printf("- ");
        }
        printf("\n");
    }

    printf("Total Page Faults = %d\n", faults);
}

int main() {
    int choice;

    while(1) {
        printf("\n=============================\n");
        printf("   Page Replacement Algos    \n");
        printf("=============================\n");
        printf("1. FIFO\n");
        printf("2. LRU\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if(choice == 1) {
            FIFO();
        } 
        else if(choice == 2) {
            LRU();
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
