#include <stdio.h>
#include <string.h>

typedef enum { NEW, READY, RUNNING, WAITING, TERMINATED } State;

int main(void) {
    const char *names[] = {
        "NEW", "READY", "RUNNING", "WAITING", "TERMINATED"
    };
    State state = NEW;
    char line[32];
    int steps = 0;

    puts("Process-state simulator: one simulated process.");
    puts("a=admit, d=dispatch, i=I/O request, c=I/O complete");
    puts("t=time slice expires, f=finish, q=quit simulator");

    while (state != TERMINATED) {
        printf("\nCurrent state: %s\n", names[state]);
        printf("Enter one lowercase letter: ");
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL) {
            puts("\nInput ended. Simulator stopped.");
            return 0;
        }
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            fprintf(stderr, "Input too long. Restart the simulator.\n");
            return 1;
        }
        line[strcspn(line, "\r\n")] = '\0';
        if (strcmp(line, "q") == 0) {
            printf("Simulator stopped; model state is %s.\n", names[state]);
            return 0;
        }

        State next = state;
        const char *reason = "";
        if (strcmp(line, "a") == 0 && state == NEW) {
            next = READY;
            reason = "admitted to the ready queue";
        } else if (strcmp(line, "d") == 0 && state == READY) {
            next = RUNNING;
            reason = "CPU dispatch";
        } else if (strcmp(line, "i") == 0 && state == RUNNING) {
            next = WAITING;
            reason = "waiting for I/O";
        } else if (strcmp(line, "c") == 0 && state == WAITING) {
            next = READY;
            reason = "I/O completed; ready for CPU";
        } else if (strcmp(line, "t") == 0 && state == RUNNING) {
            next = READY;
            reason = "time slice expired";
        } else if (strcmp(line, "f") == 0 && state == RUNNING) {
            next = TERMINATED;
            reason = "execution finished";
        }

        if (next == state) {
            puts("Rejected: event is not valid in this state.");
            continue;
        }
        steps++;
        printf("%d. %s -> %s (%s)\n", steps,
               names[state], names[next], reason);
        state = next;
    }
    puts("The simulated process has terminated.");
    return 0;
}

