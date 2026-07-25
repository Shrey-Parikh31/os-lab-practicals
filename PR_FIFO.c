#include <stdio.h>

int main() {
    int n, frames;
    printf("Enter number of pages: ");
    scanf("%d", &n);

    int pages[n];
    printf("Enter the page reference string: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &frames);

    int frame[frames], pointer = 0, faults = 0;

    for (int i = 0; i < frames; ++i) frame[i] = -1;

    for (int i = 0; i < n; ++i) {
        int flag = 0;

        for (int j = 0; j < frames; ++j) {
            if (frame[j] == pages[i]) {
                flag = 1;
                break;
            }
        }

        if (!flag) {
            frame[pointer] = pages[i];
            pointer = (pointer + 1) % frames;
            faults++;
        }
    }

    printf("FIFO Page Faults: %d\n", faults);
    return 0;
}
