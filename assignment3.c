#include <stdio.h>
#include <string.h>

int main(void) {
    const int totalStudents = 3;
    int rollNo = 0;
    int topRoll = 0;
    char name[50];
    char topName[50] = "";
    float marks = 0.0f;
    float sumMarks = 0.0f;
    float topMarks = -1.0f;

    /* STEP 1: WRITE MULTIPLE RECORDS TO FILE */
    FILE *file = fopen("aiml_records.txt", "w");
    if (file == NULL) {
        printf("Error: Could not open 'aiml_records.txt' for writing.\n");
        return 1;
    }

    printf("=== Enter Details for %d AI-ML Students ===\n", totalStudents);
    for (int i = 0; i < totalStudents; i++) {
        printf("\nStudent %d:\n", i + 1);

        printf("  Roll Number: ");
        scanf("%d", &rollNo);

        printf("  Full Name  : ");
        scanf(" %49[^\n]", name);

        printf("  Marks      : ");
        scanf("%f", &marks);

        sumMarks += marks;
        if (marks > topMarks) {
            topMarks = marks;
            topRoll = rollNo;
            strncpy(topName, name, sizeof(topName) - 1);
            topName[sizeof(topName) - 1] = '\0';
        }

        fprintf(file, "Roll: %-3d | Name: %-18s | Marks: %.2f\n", rollNo, name, marks);
    }

    fprintf(file, "-----------------------------------------------------\n");
    fprintf(file, "Class Average: %.2f | Topper: %s (Roll %d, %.2f)\n",
            sumMarks / totalStudents, topName, topRoll, topMarks);
    fclose(file);

    printf("\nAll %d records saved to 'aiml_records.txt'!\n\n", totalStudents);

    /* STEP 2: READ ALL RECORDS BACK FROM FILE */
    file = fopen("aiml_records.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open 'aiml_records.txt' for reading.\n");
        return 1;
    }

    printf("=== Reading 'aiml_records.txt' ===\n");
    char buffer[160];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }

    fclose(file);
    return 0;
    }
