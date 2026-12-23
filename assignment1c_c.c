#include <stdio.h>

int main(void) {
    int countdown = 6;
    int steps = 0;

    printf("=== Launch Countdown Timer ===\n");
    while (countdown > 0) {
        printf("T-minus %d...\n", countdown);
        countdown--;
        steps++;
    }

    printf("Lift off! Completed %d countdown steps.\n", steps);
    return 0;
}
