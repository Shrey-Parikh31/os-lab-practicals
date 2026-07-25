#include <stdio.h>

struct Process {
    int pid;         
    int at; 
    int bt;   
    int wt; 
    int tat;
};

void calculateTimes(struct Process processes[], int n) {
    int ct = 0;
    for (int i = 0; i < n; i++) {
        if (ct < processes[i].at)
            ct = processes[i].at;
        processes[i].wt = ct - processes[i].at;
        processes[i].tat = processes[i].wt + processes[i].bt;
        ct += processes[i].bt;
    }
}

void displayResults(struct Process processes[], int n) {
    printf("PID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].at,
               processes[i].bt, processes[i].wt, processes[i].tat);
    }
}

int main() {
    int n;
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    struct Process processes[n];

    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        printf("Enter arrival time and burst time for process %d: ", i + 1);
        scanf("%d %d", &processes[i].at, &processes[i].bt);
    }

    calculateTimes(processes, n);

    displayResults(processes, n);

    return 0;
}