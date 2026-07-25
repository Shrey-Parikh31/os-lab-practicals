#include <stdio.h>

struct Process {
    int pid;
    int arrivalTime;
    int burstTime;
    int priority;
    int waitingTime;
    int turnaroundTime;
    int completed;
};
5
void sortByArrival(struct Process processes[], int n) {
    struct Process temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (processes[j].arrivalTime > processes[j + 1].arrivalTime ||
                (processes[j].arrivalTime == processes[j + 1].arrivalTime && processes[j].priority > processes[j + 1].priority)) {
                temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
}

void priorityScheduling(struct Process processes[], int n) {
    int completed = 0, currentTime = 0, minIndex;

    while (completed < n) {
        minIndex = -1;
        int highestPriority = 9999;

        for (int i = 0; i < n; i++) {
            if (!processes[i].completed && processes[i].arrivalTime <= currentTime) {
                if (processes[i].priority < highestPriority) {
                    highestPriority = processes[i].priority;
                    minIndex = i;
                }
            }
        }

        if (minIndex == -1) {
            currentTime++;
        } else {

            processes[minIndex].waitingTime = currentTime - processes[minIndex].arrivalTime;
            processes[minIndex].turnaroundTime = processes[minIndex].waitingTime + processes[minIndex].burstTime;
            currentTime += processes[minIndex].burstTime;
            processes[minIndex].completed = 1;
            completed++;
        }
    }
}

void displayResults(struct Process processes[], int n) {
    printf("\nPID\tArrival Time\tBurst Time\tPriority\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", 
                processes[i].pid, processes[i].arrivalTime, processes[i].burstTime, 
                processes[i].priority, processes[i].waitingTime, processes[i].turnaroundTime);
    }
}

int main() {
    int n;
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    struct Process processes[n];

    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;
        printf("Enter arrival time, burst time, and priority for process %d: ", i + 1);
        scanf("%d %d %d", &processes[i].arrivalTime, &processes[i].burstTime, &processes[i].priority);
        processes[i].completed = 0;
    }

    sortByArrival(processes, n);

    priorityScheduling(processes, n);

    displayResults(processes, n);

    return 0;
}
