#include <stdio.h>
#include <string.h>

#define MAX 100

struct Maintenance {
    int id;
    char parkName[50];
    char issue[100];
    char status[20];
    int priority;
};

struct Maintenance records[MAX];
int count = 0;
int nextId = 1;

void addComplaint() {
    if (count >= MAX) {
        printf("\nStorage limit reached!\n");
        return;
    }

    struct Maintenance m;

    m.id = nextId++;

    printf("\n--- Register Maintenance Complaint ---\n");

    printf("Enter Park Name: ");
    scanf(" %49[^\n]", m.parkName);

    printf("Enter Issue: ");
    scanf(" %99[^\n]", m.issue);

    printf("Priority (1-High, 2-Medium, 3-Low): ");
    scanf("%d", &m.priority);

    if (m.priority < 1 || m.priority > 3) {
        printf("Invalid priority!\n");
        nextId--;
        return;
    }

    strcpy(m.status, "Pending");

    records[count] = m;
    count++;

    printf("\nComplaint registered successfully!\n");
    printf("Complaint ID: %d\n", m.id);
}

void viewComplaints() {
    printf("\n--- Maintenance Complaints ---\n");

    if (count == 0) {
        printf("No complaints available.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nComplaint ID: %d\n", records[i].id);
        printf("Park Name: %s\n", records[i].parkName);
        printf("Issue: %s\n", records[i].issue);

        printf("Priority: ");

        switch (records[i].priority) {
            case 1:
                printf("High\n");
                break;
            case 2:
                printf("Medium\n");
                break;
            case 3:
                printf("Low\n");
                break;
        }

        printf("Status: %s\n", records[i].status);
    }
}

void searchComplaint() {
    int id, found = 0;

    printf("\nEnter Complaint ID: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (records[i].id == id) {
            printf("\nComplaint Found!\n");
            printf("Park: %s\n", records[i].parkName);
            printf("Issue: %s\n", records[i].issue);
            printf("Status: %s\n", records[i].status);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Complaint not found.\n");
    }
}

void updateStatus() {
    int id, found = 0, choice;

    printf("\nEnter Complaint ID: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (records[i].id == id) {

            printf("\n1. Pending\n");
            printf("2. In Progress\n");
            printf("3. Completed\n");

            printf("Select New Status: ");
            scanf("%d", &choice);

            switch (choice) {
                case 1:
                    strcpy(records[i].status, "Pending");
                    break;

                case 2:
                    strcpy(records[i].status, "In Progress");
                    break;

                case 3:
                    strcpy(records[i].status, "Completed");
                    break;

                default:
                    printf("Invalid status choice!\n");
                    return;
            }

            printf("Status updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Complaint not found.\n");
    }
}

void generateReport() {
    int pending = 0;
    int progress = 0;
    int completed = 0;

    printf("\n--- Park Maintenance Report ---\n");

    for (int i = 0; i < count; i++) {
        if (strcmp(records[i].status, "Pending") == 0)
            pending++;

        else if (strcmp(records[i].status, "In Progress") == 0)
            progress++;

        else if (strcmp(records[i].status, "Completed") == 0)
            completed++;
    }

    printf("Total Complaints: %d\n", count);
    printf("Pending: %d\n", pending);
    printf("In Progress: %d\n", progress);
    printf("Completed: %d\n", completed);
}

int main() {
    int choice;

    do {
        printf("\n================================\n");
        printf(" PUBLIC PARK MAINTENANCE MANAGER\n");
        printf("================================\n");

        printf("1. Register Complaint\n");
        printf("2. View All Complaints\n");
        printf("3. Search Complaint\n");
        printf("4. Update Complaint Status\n");
        printf("5. Generate Report\n");
        printf("6. Exit\n");

        printf("\nEnter Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            choice = 0;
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
                generateReport();
                break;

            case 6:
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 6);

    return 0;
}
