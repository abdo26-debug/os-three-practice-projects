#include <stdio.h>

#define FRAME_COUNT 3

int main(void) {
    int references[] = {1, 2, 3, 1, 4, 2, 5, 1, 2, 3};
    const int n = (int)(sizeof references / sizeof references[0]);
    int frames[FRAME_COUNT];
    int next = 0;
    int hits = 0;
    int faults = 0;

    if (n < 1 || n > 20) {
        fprintf(stderr, "Use 1 to 20 page references.\n");
        return 1;
    }
    for (int i = 0; i < n; i++) {
        if (references[i] < 0 || references[i] > 9) {
            fprintf(stderr, "Page numbers must be 0 to 9.\n");
            return 1;
        }
    }
    for (int j = 0; j < FRAME_COUNT; j++) {
        frames[j] = -1;
    }

    puts("FIFO page replacement: 3 initially empty frames.");
    puts("Step Page  F1 F2 F3  Result  Next");
    for (int i = 0; i < n; i++) {
        int page = references[i];
        int hit = 0;
        for (int j = 0; j < FRAME_COUNT; j++) {
            if (frames[j] == page) {
                hit = 1;
                break;
            }
        }
        if (hit) {
            hits++;
        } else {
            faults++;
            frames[next] = page;
            next = (next + 1) % FRAME_COUNT;
        }

        printf("%4d %4d ", i + 1, page);
        for (int j = 0; j < FRAME_COUNT; j++) {
            if (frames[j] == -1) {
                printf("  -");
            } else {
                printf(" %2d", frames[j]);
            }
        }
        printf("  %-5s   F%d\n", hit ? "HIT" : "FAULT", next + 1);
    }
    printf("Hits: %d\n", hits);
    printf("Faults: %d\n", faults);
    printf("Total references: %d\n", n);
    printf("Fault rate: %.2f%%\n", 100.0 * faults / n);
    return 0;
}
