#include <stdio.h>
#include <string.h>

#define MAX 100

struct Student {
    int id;
    char name[50];
    char route[50];
    int busNumber;
    float monthlyFee;
};

struct Student students[MAX];
int count = 0;

void addStudent() {
    if (count >= MAX) {
        printf("\nStudent storage is full!\n");
        return;
    }

    struct Student s;

    printf("\nEnter Student ID: ");

    if (scanf("%d", &s.id) != 1) {
        printf("Invalid ID!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (students[i].id == s.id) {
            printf("Student ID already exists!\n");
            return;
        }
    }

    printf("Enter Student Name: ");
    scanf(" %49[^\n]", s.name);

    printf("Enter Bus Route: ");
    scanf(" %49[^\n]", s.route);

    printf("Enter Bus Number: ");
    if (scanf("%d", &s.busNumber) != 1 || s.busNumber <= 0) {
        printf("Invalid bus number!\n");
        return;
    }

    printf("Enter Monthly Transport Fee: ");
    if (scanf("%f", &s.monthlyFee) != 1 || s.monthlyFee < 0) {
        printf("Invalid fee!\n");
        return;
    }

    students[count++] = s;

    printf("\nStudent registered successfully!\n");
}

void viewStudents() {
    if (count == 0) {
        printf("\nNo student records found!\n");
        return;
    }

    printf("\n===== STUDENT TRANSPORT RECORDS =====\n");

    for (int i = 0; i < count; i++) {
        printf("\nStudent ID: %d\n", students[i].id);
        printf("Name: %s\n", students[i].name);
        printf("Route: %s\n", students[i].route);
        printf("Bus Number: %d\n", students[i].busNumber);
        printf("Monthly Fee: Rs. %.2f\n", students[i].monthlyFee);
    }
}

void searchStudent() {
    int id;

    printf("\nEnter Student ID: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (students[i].id == id) {
            printf("\nStudent Found!\n");
            printf("Name: %s\n", students[i].name);
            printf("Route: %s\n", students[i].route);
            printf("Bus Number: %d\n", students[i].busNumber);
            printf("Monthly Fee: Rs. %.2f\n",
                   students[i].monthlyFee);
            return;
        }
    }

    printf("\nStudent not found!\n");
}

void routeSummary() {
    char route[50];
    int total = 0;

    printf("\nEnter Route Name: ");
    scanf(" %49[^\n]", route);

    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].route, route) == 0) {
            total++;
        }
    }

    printf("\nRoute: %s\n", route);
    printf("Total Students: %d\n", total);
}

void calculateFees() {
    float total = 0;

    for (int i = 0; i < count; i++) {
        total += students[i].monthlyFee;
    }

    printf("\nTotal Registered Students: %d\n", count);
    printf("Total Monthly Transport Fees: Rs. %.2f\n", total);
}

int main() {
    int choice = 0;

    do {
        printf("\n===== SCHOOL BUS TRANSPORT MANAGER =====\n");
        printf("1. Register Student\n");
        printf("2. View Student Records\n");
        printf("3. Search Student\n");
        printf("4. Route-wise Student Summary\n");
        printf("5. Calculate Monthly Fees\n");
        printf("6. Exit\n");

        printf("\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                routeSummary();
                break;

            case 5:
                calculateFees();
                break;

            case 6:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}
