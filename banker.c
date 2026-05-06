#include <stdio.h>

int main() {
    int n, m;
    int i, j, k;

    // 1. Input Processes and Resources
    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter number of resources: ");
    scanf("%d", &m);

    int alloc[n][m], max[n][m], need[n][m];
    int avail[m];

    // 2. Input Allocation Matrix
    printf("\nEnter Allocation Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            scanf("%d", &alloc[i][j]);
        }
    }

    // 3. Input Maximum Matrix
    printf("\nEnter Maximum Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    // 4. Input Available Resources
    printf("\nEnter Available Resources:\n");
    for (i = 0; i < m; i++) {
        scanf("%d", &avail[i]);
    }

    // 5. Calculate Need Matrix
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    // 6. Initialization for Safe State Check
    int finish[n], safeSeq[n];
    int work[m];

    for (i = 0; i < n; i++) {
        finish[i] = 0;
    }

    for (i = 0; i < m; i++) {
        work[i] = avail[i];
    }

    int count = 0;

    // 7. Banker's Algorithm Logic
    while (count < n) {
        int found = 0;
        for (i = 0; i < n; i++) {
            if (finish[i] == 0) {
                for (j = 0; j < m; j++) {
                    if (need[i][j] > work[j])
                        break;
                }

                // If all needs of Pi can be met
                if (j == m) {
                    for (k = 0; k < m; k++) {
                        work[k] += alloc[i][k];
                    }
                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        // If no process could be found in this pass, system is unsafe
        if (found == 0) {
            printf("\nSystem is NOT in safe state\n");
            return 0;
        }
    }

    // 8. Output Safe Sequence
    printf("\nSystem is in SAFE state\nSafe sequence is:\n");
    for (i = 0; i < n; i++) {
        printf("P%d ", safeSeq[i]);
    }
    printf("\n");

    return 0;
}
