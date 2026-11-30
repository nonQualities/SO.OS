
#include <stdio.h>


int main() {

    
    int n;
    int m;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    
    printf("Enter number of resources: ");
    scanf("%d", &m);

    int alloc[n][m]; //alloacted
    int max[n][m]; // maximum available resources
    int need[n][m]; //kimaaan lageee
    int avail[m]; // kiman baki rol\
    int finish[n]; // ses keta hol
    int safe[n]; // kun keta process safe hoii

    // Allocation matrix
    printf("Enter allocation matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    // Maximum demand matrix
    printf("Enter maximum matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            scanf("%d", &max[i][j]);

    // Available resources
    printf("Enter available resources:\n");
    for (int j = 0; j < m; j++)
        scanf("%d", &avail[j]);

    // Calculate Need = Max - Allocation
    for (int i = 0; i < n; i++) {
      //finished array in ith pos is zero means process is active
      finish[i] = 0; 
        
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];
    }

    // Safety algorithm
    int count = 0;

    while (count < n) {
        int found = 0;

        for (int i = 0; i < n; i++) {
            if (finish[i] == 0) {
                int j;

                for (j = 0; j < m; j++)
                    if (need[i][j] > avail[j])
                        break;

                // it means all process have been completed thus 
                // we de-allocate the resources consumed
                if (j == m) {
                    for (int k = 0; k < m; k++)
                        avail[k] += alloc[i][k];

                    safe[count++] = i; // whatever the count of safe was, we add one more
                    finish[i] = 1; // P_i is marked as finished
                    found = 1; // marked as true
                }
            }
        }
        // no process found, system might go into deadlock 
        // unsafe state
        if (found == 0)
            break;
    }

    // Print result
    if (count == n) {
        printf("\nSystem is in SAFE state.\n");
        printf("Safe sequence: ");

        for (int i = 0; i < n; i++)
            printf("P%d ", safe[i]);
    }
    else {
        printf("\nSystem is in UNSAFE state.\n");
    }

    return 0;

  
}
