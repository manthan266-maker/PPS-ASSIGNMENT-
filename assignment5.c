#include <stdio.h>   // Provides printf, scanf, FILE, fopen, fprintf, fgets, fclose
#include <string.h>  // Provides strncpy for safe string copying

int main(void) {
    const int totalStudents = 3; // Fixed count of student records to store
    int rollNo = 0;              // Stores current student's roll number
    int topRoll = 0;             // Stores roll number of highest-scoring student
    char name[50];               // Buffer for full name (max 49 chars + '\0')
    char topName[50] = "";       // Buffer for top scorer's name (initialized empty)
    float marks = 0.0f;          // Stores current student's marks (decimal value)
    float sumMarks = 0.0f;       // Running total used to compute class average
    float topMarks = -1.0f;      // Sentinel value lower than any valid mark (0-100)

    /* ---------- STEP 1: WRITE STUDENT RECORDS TO FILE ---------- */

    // fopen() opens/creates "aiml_records.txt" in "w" (write/overwrite) mode.
    FILE *file = fopen("aiml_records.txt", "w");

    // Always verify the FILE pointer before writing to prevent crashes.
    if (file == NULL) {
        printf("Error: Could not open 'aiml_records.txt' for writing.\n");
        return 1; // Non-zero exit code signals a runtime error
    }

    printf("=== Enter Details for %d AI-ML Students ===\n", totalStudents);

    // Repeat input and file-write steps for each student (i = 0, 1, 2).
    for (int i = 0; i < totalStudents; i++) {
        printf("\nStudent %d:\n", i + 1); // Display 1-based numbering for users

        printf("  Roll Number: ");
        scanf("%d", &rollNo);            // & passes the memory address of rollNo

        printf("  Full Name  : ");
        scanf(" %49[^\n]", name);        // Leading space skips '\n'; reads full line safely

        printf("  Marks      : ");
        scanf("%f", &marks);             // %f reads a floating-point score

        sumMarks += marks;               // Accumulate marks for average calculation

        // Track the highest score encountered so far and record student details.
        if (marks > topMarks) {
            topMarks = marks;
            topRoll = rollNo;
            strncpy(topName, name, sizeof(topName) - 1);
            topName[sizeof(topName) - 1] = '\0'; // Guarantee null termination
        }

        // fprintf() writes formatted text into the file stream instead of stdout.
        fprintf(file, "Roll: %-3d | Name: %-18s | Marks: %.2f\n", rollNo, name, marks);
    }

    // Write a clean divider and summary line showing class average and topper.
    fprintf(file, "-----------------------------------------------------\n");
    fprintf(file, "Class Average: %.2f | Topper: %s (Roll %d, %.2f)\n",
            sumMarks / totalStudents, topName, topRoll, topMarks);

    // Always flush and close the file stream after writing is complete.
    fclose(file);
    printf("\nAll %d records saved to 'aiml_records.txt'!\n\n", totalStudents);

    /* ---------- STEP 2: READ SAVED RECORDS BACK FROM FILE ---------- */

    // Reopen the same file in "r" (read-only) mode to verify saved contents.
    file = fopen("aiml_records.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open 'aiml_records.txt' for reading.\n");
        return 1;
    }

    printf("=== Reading 'aiml_records.txt' ===\n");
    char buffer[160]; // Temporary buffer holding one line at a time

    // fgets() reads up to sizeof(buffer)-1 chars per line and returns NULL at EOF.
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer); // Each line already ends with '\n'
    }

    fclose(file); // Release the read handle cleanly
    return 0;     // 0 indicates successful program execution
}
