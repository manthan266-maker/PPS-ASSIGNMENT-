#include <stdio.h>

int main(void) {
    int studentMarks = 38;
    const int passMarks = 40;

    printf("=== Student Result Checker ===\n");
    printf("Marks Obtained : %d / 100\n", studentMarks);
    printf("Passing Marks  : %d / 100\n", passMarks);

    if (studentMarks >= passMarks) {
        printf("Result         : PASSED\n");
    } else {
        printf("Result         : FAILED (short by %d marks)\n", passMarks - studentMarks);
    }

    return 0;
}
