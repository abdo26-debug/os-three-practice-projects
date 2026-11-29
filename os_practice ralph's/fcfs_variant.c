#include <stdio.h>

int main(void) {
    int burst[] = {2, 4, 2, 1};
    const int n = (int)(sizeof burst / sizeof burst[0]);
    int time = 0;
    double total_wait = 0.0;
    double total_turnaround = 0.0;

    if (n < 1 || n > 10) {
        fprintf(stderr, "Use 1 to 10 processes.\n");
        return 1;
    }
    for (int i = 0; i < n; i++) {
        if (burst[i] < 1 || burst[i] > 100) {
            fprintf(stderr, "Each burst must be 1 to 100.\n");
            return 1;
        }
    }

    puts("FCFS: all arrival times are 0.");
    puts("Tie order is array order. One CPU; no I/O.");
    puts("PID  Burst  Start  Finish  Wait  Turnaround");
    for (int i = 0; i < n; i++) {
        int start = time;
        int finish = start + burst[i];
        int wait = start;
        int turnaround = finish;
        printf("P%-3d %-6d %-6d %-7d %-5d %d\n",
               i + 1, burst[i], start, finish, wait, turnaround);
        total_wait += wait;
        total_turnaround += turnaround;
        time = finish;
    }
    printf("Average waiting time: %.2f\n", total_wait / n);
    printf("Average turnaround time: %.2f\n", total_turnaround / n);

    printf("Timeline: 0");
    time = 0;
    for (int i = 0; i < n; i++) {
        time += burst[i];
        printf(" --P%d--> %d", i + 1, time);
    }
    putchar('\n');
    return 0;
}
