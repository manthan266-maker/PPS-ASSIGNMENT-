#include <stdio.h>

int main(void) {
    int studentAge = 0;

    printf("=== Student Age Verification ===\n");
    printf("Enter your age: ");

    if (scanf("%d", &studentAge) != 1 || studentAge < 0) {
        printf("Invalid input! Please enter a valid non-negative age.\n");
        return 1;
    }

    printf("Recorded age: %d years\n", studentAge);
    if (studentAge >= 18) {
        printf("Status: Eligible to vote.\n");
    } else {
        printf("Status: Minor (below voting age).\n");
    }

    return 0;
}
