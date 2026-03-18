#include <stdio.h>

int main() {
    int n, i, time = 0, remain, quantum;
    int at[20], bt[20], rt[20], ct[20], wt[20], tat[20];
    int completed[20] = {0};

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        printf("Enter Arrival Time and Burst Time for Process %d: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
        rt[i] = bt[i];
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &quantum);

    remain = n;

    while(remain > 0) {
        int executed = 0;

        for(i = 0; i < n; i++) {
            if(at[i] <= time && rt[i] > 0) {
                executed = 1;

                if(rt[i] <= quantum) {
                    time += rt[i];
                    rt[i] = 0;
                    ct[i] = time;
                    completed[i] = 1;
                    remain--;
                } else {
                    rt[i] -= quantum;
                    time += quantum;
                }
            }
        }

        if(!executed) {
            time++; // CPU idle
        }
    }

    float total_wt = 0, total_tat = 0;

    for(i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        total_wt += wt[i];
        total_tat += tat[i];
    }

    printf("\nPID\tAT\tBT\tCT\tWT\tTAT\n");
    for(i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, at[i], bt[i], ct[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f", total_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat / n);

    return 0;
}