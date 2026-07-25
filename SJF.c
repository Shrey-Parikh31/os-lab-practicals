#include <stdio.h>

struct Process {
    int pid;
    int at;
    int bt;
    int wt;
    int tat;
    int completed;
};

void sortByArrival(struct Process processes[], int n) {
    struct Process temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (processes[j].at > processes[j + 1].at ||
                (processes[j].at == processes[j + 1].at && processes[j].bt > processes[j + 1].bt)) {
                temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
}

void sjfScheduling(struct Process processes[], int n) {
    int completed = 0, currentTime = 0, minIndex;
    while (completed < n) {
        minIndex = -1;
        int minBurst = 9999;

        for (int i = 0; i < n; i++) {
            if (!processes[i].completed && processes[i].at <= currentTime) {
                if (processes[i].bt < minBurst) {
                    minBurst = processes[i].bt;
                    minIndex = i;
                }
            }
        }

        if (minIndex == -1) {
            currentTime++;
        } else {

            processes[minIndex].wt = currentTime - processes[minIndex].at;
            processes[minIndex].tat = processes[minIndex].wt + processes[minIndex].bt;
            currentTime += processes[minIndex].bt;
            processes[minIndex].completed = 1;
            completed++;
        }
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
        processes[i].completed = 0;
    }

    sortByArrival(processes, n);

    sjfScheduling(processes, n);

    displayResults(processes, n);

    return 0;
}
