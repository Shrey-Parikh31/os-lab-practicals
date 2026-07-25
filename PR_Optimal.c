#include <stdio.h>

int predict(int pages[], int n, int frame[], int index, int frames) {
    int res = -1, farthest = index;

    for (int i = 0; i < frames; ++i) {
        int j;
        for (j = index; j < n; ++j) {
            if (frame[i] == pages[j]) {
                if (j > farthest) {
                    farthest = j;
                    res = i;
                }
                break;
            }
        }

        if (j == n)
            return i;
    }

    return (res == -1) ? 0 : res;
}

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

    int frame[frames], faults = 0;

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
            int pos = -1;
            for (int j = 0; j < frames; ++j) {
                if (frame[j] == -1) {
                    pos = j;
                    break;
                }
            }

            if (pos == -1)
                pos = predict(pages, n, frame, i + 1, frames);

            frame[pos] = pages[i];
            faults++;
        }
    }

    printf("Optimal Page Faults: %d\n", faults);
    return 0;
}
