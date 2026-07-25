#include <stdio.h>

struct Process {
    int pid;
    int at;
    int bt;
    int rt;
    int wt;
    int tat;
}typedef shrey;

void RRS(shrey processes[], int n, int timeQuantum) {
    int currentTime = 0, completed = 0;
    int queue[n], front = 0, rear = 0;
    int visited[n];

    for (int i = 0; i < n; i++) {
        processes[i].rt = processes[i].bt;
        processes[i].wt = 0;
        visited[i] = 0;
    }

    queue[rear++] = 0;
    visited[0] = 1;

    while (completed < n) {
        int processIndex = queue[front++];
        int execTime = (processes[processIndex].rt > timeQuantum) ? timeQuantum : processes[processIndex].rt;
        currentTime += execTime;
        processes[processIndex].rt -= execTime;

        for (int i = 0; i < n; i++) {
            if (!visited[i] && processes[i].at <= currentTime) {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }

        if (processes[processIndex].rt > 0) {
            queue[rear++] = processIndex;
        } else {
            processes[processIndex].tat = currentTime - processes[processIndex].at;
            processes[processIndex].wt = processes[processIndex].tat - processes[processIndex].bt;
            completed++;
        }
    }
}

void displayResults(shrey processes[], int n) {
    printf("\nPID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].arrivalTime, 
               processes[i].bt, processes[i].wt, processes[i].tat);
    }
}

int main() {
    int n, timeQuantum;
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    shrey processes[n];

    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        printf("Enter arrival time and burst time for process %d: ", i + 1);
        scanf("%d %d", &processes[i].arrivalTime, &processes[i].bt);
    }

    printf("Enter the time quantum: ");
    scanf("%d", &timeQuantum);

    RRS(processes, n, timeQuantum);
    displayResults(processes, n);

    return 0;
}