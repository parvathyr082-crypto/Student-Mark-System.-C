#include <stdio.h>
#include <stdlib.h>

// Structure definition
struct Student {
    int roll;
    char name[50];
    float m1, m2, m3;
};

// Function to add student
void addStudent() {
    struct Student s;
    FILE *fp = fopen("students.dat", "ab");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Roll No: ");
    scanf("%d", &s.roll);

    printf("Enter Name: ");
    scanf("%s", s.name);

    printf("Enter Marks of 3 subjects: ");
    scanf("%f %f %f", &s.m1, &s.m2, &s.m3);

    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);

    printf("Record Added Successfully!\n");
}

// Function to display students
void displayStudents() {
    struct Student s;
    FILE *fp = fopen("students.dat", "rb");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\n--- Student Records ---\n");

    while (fread(&s, sizeof(s), 1, fp)) {
        printf("\nRoll No: %d", s.roll);
        printf("\nName: %s", s.name);
        printf("\nMarks: %.2f %.2f %.2f\n", s.m1, s.m2, s.m3);
    }

    fclose(fp);
}

// Function to generate rank list
void rankList() {
    struct Student s[100];
    int count = 0, i, j;
    FILE *fp = fopen("students.dat", "rb");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    // Read data into array
    while (fread(&s[count], sizeof(struct Student), 1, fp)) {
        count++;
    }
    fclose(fp);

    // Sort based on total marks (descending)
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            float total1 = s[i].m1 + s[i].m2 + s[i].m3;
            float total2 = s[j].m1 + s[j].m2 + s[j].m3;

            if (total2 > total1) {
                struct Student temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    // Display rank list
    printf("\n--- Rank List ---\n");
    for (i = 0; i < count; i++) {
        float total = s[i].m1 + s[i].m2 + s[i].m3;
        printf("\nRank %d: %s (Total Marks: %.2f)", i + 1, s[i].name, total);
    }
    printf("\n");
}

// Main function
int main() {
    int choice;

    while (1) {
        printf("\n===== Student Management System =====");
        printf("\n1. Add Student");
        printf("\n2. Display Students");
        printf("\n3. Rank List");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                rankList();
                break;
            case 4:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
