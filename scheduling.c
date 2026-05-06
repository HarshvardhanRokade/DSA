#include <stdio.h>
#include <stdlib.h>

void FCFS() {
        int n, i;

        printf("\n--- FCFS ---\n");
        printf("Enter number of processes: ");
        scanf("%d", &n);

        int bt[n], wt[n], tat[n];

        for(i = 0; i < n; i++) {
                printf("BT of P%d: ", i + 1); // Added +1 to match SJF formatting
                scanf("%d", &bt[i]);
        }

        wt[0] = 0;

        for(i = 1; i < n; i++) {
                wt[i] = wt[i-1] + bt[i-1];
        }

        for(i = 0; i < n; i++) {
                tat[i] = wt[i] + bt[i];
        }

        printf("\nProcess\tBT\tWT\tTAT\n");
        for(i = 0; i < n; i++) {
                printf("P%d\t%d\t%d\t%d\n", i + 1, bt[i], wt[i], tat[i]);
        }
}

void roundRobin() {
        int i, n, tq, time = 0, done;

        printf("\n--- Round Robin ---\n");
        printf("Enter number of processes: ");
        scanf("%d", &n);

        int bt[n], rem[n], wt[n], tat[n];

        for(i = 0; i < n; i++) {
                printf("BT of P%d: ", i + 1); // Added +1 to match SJF formatting
                scanf("%d", &bt[i]);
                rem[i] = bt[i];
                wt[i] = 0;
        }

        printf("Enter time quantum: ");
        scanf("%d", &tq);

        while(1) {
                done = 1;

                for(i = 0; i < n; i++) {
                        if(rem[i] > 0) {
                                done = 0; // There is still a pending process

                                if(rem[i] > tq) {
                                        time += tq;
                                        rem[i] -= tq;
                                } else {
                                        time += rem[i];
                                        wt[i] = time - bt[i];
                                        rem[i] = 0;
                                }
                        }
                }

                if(done == 1) {
                        break; 
                }
        }

        for(i = 0; i < n; i++) {
                tat[i] = wt[i] + bt[i];
        }

        printf("\nProcess\tBT\tWT\tTAT\n");
        for(i = 0; i < n; i++) {
                printf("P%d\t%d\t%d\t%d\n", i + 1, bt[i], wt[i], tat[i]);
        }
}

void SJF() {
        int n, bt[20], wt[20], tat[20], p[20], i, j, temp;
        float avg_wt = 0, avg_tat = 0;

        printf("\n--- Shortest Job First (SJF) ---\n");
        printf("Enter number of processes: ");
        scanf("%d", &n);

        for(i = 0; i < n; i++) {
                p[i] = i + 1; // Initialize Process IDs
                printf("Enter Burst Time for P%d: ", i + 1);
                scanf("%d", &bt[i]);
        }

        // Sorting burst time AND Process IDs
        for(i = 0; i < n; i++) {
                for(j = i + 1; j < n; j++) {
                        if(bt[i] > bt[j]) {
                                // Swap Burst Time
                                temp = bt[i];
                                bt[i] = bt[j];
                                bt[j] = temp;
                                
                                // Swap Process ID so we don't lose track of it
                                temp = p[i];
                                p[i] = p[j];
                                p[j] = temp;
                        }
                }
        }

        wt[0] = 0;
        for(i = 1; i < n; i++) {
                wt[i] = wt[i-1] + bt[i-1];
        }

        for(i = 0; i < n; i++) {
                tat[i] = bt[i] + wt[i];
                avg_wt += wt[i];
                avg_tat += tat[i];
        }

        printf("\nProcess\tBT\tWT\tTAT\n");
        for(i = 0; i < n; i++) {
                printf("P%d\t%d\t%d\t%d\n", p[i], bt[i], wt[i], tat[i]);
        }

        printf("\nAverage Waiting Time = %.2f\n", avg_wt / n);
        printf("Average Turnaround Time = %.2f\n", avg_tat / n);
}

int main() {
        int choice;

        while(1) {
                printf("\n=============================\n");
                printf("  CPU Scheduling Algorithms  \n");
                printf("=============================\n");
                printf("1. FCFS\n");
                printf("2. Round Robin\n");
                printf("3. SJF\n");
                printf("4. Exit\n");
                printf("Enter choice: ");
                scanf("%d", &choice);

                if(choice == 1) {
                        FCFS();
                } 
                else if(choice == 2) {
                        roundRobin();
                }
                else if(choice == 3) {
                        SJF();
                } 
                else if(choice == 4) {
                        printf("Exiting......\n");
                        break;
                }
                else {
                        printf("Invalid choice! Please enter 1, 2, 3, or 4.\n");
                }
        }

        return 0;
}





