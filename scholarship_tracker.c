#include <stdio.h>
#include <string.h>

#define MAX 100

struct Student {
    int id;
    char name[100];
    float percentage;
    char scholarship[100];
    char status[20];
};

struct Student students[MAX];
int count = 0;
int nextId = 1;

void addStudent() {
    if (count >= MAX) {
        printf("Record limit reached!\n");
        return;
    }

    struct Student s;
    s.id = nextId++;

    printf("Enter student name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("Enter percentage: ");
    if (scanf("%f", &s.percentage) != 1) {
        printf("Invalid percentage!\n");
        while (getchar() != '\n');
        nextId--;
        return;
    }
    getchar();

    if (s.percentage < 0 || s.percentage > 100) {
        printf("Percentage must be between 0 and 100.\n");
        nextId--;
        return;
    }

    printf("Enter scholarship name: ");
    fgets(s.scholarship, sizeof(s.scholarship), stdin);
    s.scholarship[strcspn(s.scholarship, "\n")] = '\0';

    strcpy(s.status, "Pending");

    students[count++] = s;
    printf("Student record added successfully!\n");
}

void displayStudents() {
    if (count == 0) {
        printf("No records available.\n");
        return;
    }

    printf("\n--- Scholarship Records ---\n");

    for (int i = 0; i < count; i++) {
        printf("\nID: %d\n", students[i].id);
        printf("Name: %s\n", students[i].name);
        printf("Percentage: %.2f%%\n", students[i].percentage);
        printf("Scholarship: %s\n", students[i].scholarship);
        printf("Status: %s\n", students[i].status);
    }
}

void checkEligibility() {
    printf("\n--- Eligibility Report ---\n");

    if (count == 0) {
        printf("No student records available.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nStudent: %s\n", students[i].name);

        if (students[i].percentage >= 85)
            printf("Eligibility: High academic score\n");
        else if (students[i].percentage >= 60)
            printf("Eligibility: Moderate academic score\n");
        else
            printf("Eligibility: Below defined academic thresholds\n");
    }

    printf("\nNote: These are sample score categories, not official scholarship rules.\n");
}

void updateStatus() {
    int id;

    printf("Enter student ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        while (getchar() != '\n');
        return;
    }
    getchar();

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            printf("1. Pending\n2. Applied\n3. Approved\n4. Rejected\n");
            printf("Choose status: ");

            int choice;
            if (scanf("%d", &choice) != 1) {
                printf("Invalid input!\n");
                while (getchar() != '\n');
                return;
            }
            getchar();

            switch (choice) {
                case 1:
                    strcpy(students[i].status, "Pending");
                    break;
                case 2:
                    strcpy(students[i].status, "Applied");
                    break;
                case 3:
                    strcpy(students[i].status, "Approved");
                    break;
                case 4:
                    strcpy(students[i].status, "Rejected");
                    break;
                default:
                    printf("Invalid status choice!\n");
                    return;
            }

            printf("Status updated successfully!\n");
            return;
        }
    }

    printf("Student ID not found.\n");
}

void searchStudent() {
    char name[100];

    printf("Enter student name to search: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    int found = 0;

    for (int i = 0; i < count; i++) {
        if (strstr(students[i].name, name) != NULL) {
            printf("\nID: %d | Name: %s | Score: %.2f%% | Status: %s\n",
                   students[i].id,
                   students[i].name,
                   students[i].percentage,
                   students[i].status);
            found = 1;
        }
    }

    if (!found)
        printf("Student not found.\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n===== Scholarship Tracker =====\n");
        printf("1. Add Student\n");
        printf("2. View Records\n");
        printf("3. Check Score Categories\n");
        printf("4. Update Application Status\n");
        printf("5. Search Student\n");
        printf("6. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }
        getchar();

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                checkEligibility();
                break;
            case 4:
                updateStatus();
                break;
            case 5:
                searchStudent();
                break;
            case 6:
                printf("Program closed.\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
