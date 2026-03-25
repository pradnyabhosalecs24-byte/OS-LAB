#include <stdio.h>
int main() {
    int n, i, completed = 0, time = 0, min_index;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    int at[n], bt[n], ct[n], tat[n], wt[n], visited[n];
    printf("Enter Arrival Time and Burst Time:\n");
    for(i = 0; i < n; i++) {
        printf("P%d AT BT: ", i+1);
        scanf("%d %d", &at[i], &bt[i]);
        visited[i] = 0;
    }
    while(completed < n) {
        int min_bt = 9999;
        min_index = -1;
        for(i = 0; i < n; i++) {
            if(at[i] <= time && visited[i] == 0) {
                if(bt[i] < min_bt) {
                    min_bt = bt[i];
                    min_index = i;
                }
            }
        }
        if(min_index == -1) {
            time++;  // CPU idle
        } else {
            ct[min_index] = time + bt[min_index];
            time = ct[min_index];

            tat[min_index] = ct[min_index] - at[min_index];
            wt[min_index] = tat[min_index] - bt[min_index];

            visited[min_index] = 1;
            completed++;
        }
    }
    float avg_tat = 0, avg_wt = 0;
    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");
    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i+1, at[i], bt[i], ct[i], tat[i], wt[i]);
        avg_tat += tat[i];
        avg_wt += wt[i];
    }
    printf("\nAverage Turnaround Time = %.2f", avg_tat/n);
    printf("\nAverage Waiting Time = %.2f\n", avg_wt/n);

    return 0;
}
