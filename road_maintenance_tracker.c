#include <stdio.h>
#include <string.h>

#define MAX 100

struct Complaint {
    int id;
    char area[50];
    char issue[100];
    char status[20];
};

struct Complaint complaints[MAX];
int count = 0;

void addComplaint() {
    if (count >= MAX) {
        printf("\nComplaint storage is full!\n");
        return;
    }

    struct Complaint c;

    printf("\nEnter Complaint ID: ");
    scanf("%d", &c.id);

    for (int i = 0; i < count; i++) {
        if (complaints[i].id == c.id) {
            printf("Complaint ID already exists!\n");
            return;
        }
    }

    printf("Enter Area Name: ");
    scanf(" %49[^\n]", c.area);

    printf("Enter Issue Description: ");
    scanf(" %99[^\n]", c.issue);

    strcpy(c.status, "Pending");

    complaints[count] = c;
    count++;

    printf("\nComplaint registered successfully!\n");
}

void viewComplaints() {
    if (count == 0) {
        printf("\nNo complaints available.\n");
        return;
    }

    printf("\n===== ALL COMPLAINTS =====\n");

    for (int i = 0; i < count; i++) {
        printf("\nComplaint ID: %d\n", complaints[i].id);
        printf("Area: %s\n", complaints[i].area);
        printf("Issue: %s\n", complaints[i].issue);
        printf("Status: %s\n", complaints[i].status);
    }
}

void searchComplaint() {
    int id, found = 0;

    printf("\nEnter Complaint ID: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (complaints[i].id == id) {
            printf("\nComplaint Found!\n");
            printf("Area: %s\n", complaints[i].area);
            printf("Issue: %s\n", complaints[i].issue);
            printf("Status: %s\n", complaints[i].status);

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nComplaint not found!\n");
    }
}

void updateStatus() {
    int id, found = 0, choice;

    printf("\nEnter Complaint ID: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (complaints[i].id == id) {
            printf("\n1. Pending\n");
            printf("2. In Progress\n");
            printf("3. Resolved\n");

            printf("Select New Status: ");
            scanf("%d", &choice);

            switch (choice) {
                case 1:
                    strcpy(complaints[i].status, "Pending");
                    break;

                case 2:
                    strcpy(complaints[i].status, "In Progress");
                    break;

                case 3:
                    strcpy(complaints[i].status, "Resolved");
                    break;

                default:
                    printf("Invalid status choice!\n");
                    return;
            }

            printf("\nStatus updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nComplaint not found!\n");
    }
}

void countPending() {
    int pending = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(complaints[i].status, "Pending") == 0) {
            pending++;
        }
    }

    printf("\nTotal Complaints: %d\n", count);
    printf("Pending Complaints: %d\n", pending);
}

int main() {
    int choice;

    do {
        printf("\n===== ROAD MAINTENANCE TRACKER =====\n");
        printf("1. Register Complaint\n");
        printf("2. View All Complaints\n");
        printf("3. Search Complaint\n");
        printf("4. Update Complaint Status\n");
        printf("5. Count Pending Complaints\n");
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
                addComplaint();
                break;

            case 2:
                viewComplaints();
                break;

            case 3:
                searchComplaint();
                break;

            case 4:
                updateStatus();
                break;

            case 5:
                countPending();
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
