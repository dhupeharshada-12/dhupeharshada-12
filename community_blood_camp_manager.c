#include <stdio.h>
#include <string.h>

#define MAX 100

struct Donor {
    int id;
    char name[50];
    char bloodGroup[5];
    char city[50];
};

struct Donor donors[MAX];
int count = 0;

void registerDonor() {
    if (count >= MAX) {
        printf("\nDonor limit reached!\n");
        return;
    }

    struct Donor d;

    printf("\n--- Donor Registration ---\n");

    printf("Enter Donor ID: ");
    if (scanf("%d", &d.id) != 1) {
        printf("Invalid ID!\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < count; i++) {
        if (donors[i].id == d.id) {
            printf("Donor ID already exists!\n");
            return;
        }
    }

    printf("Enter Donor Name: ");
    scanf(" %49[^\n]", d.name);

    printf("Enter Blood Group: ");
    scanf("%4s", d.bloodGroup);

    printf("Enter City: ");
    scanf(" %49[^\n]", d.city);

    donors[count] = d;
    count++;

    printf("\nDonor registered successfully!\n");
}

void viewDonors() {
    printf("\n--- Registered Donors ---\n");

    if (count == 0) {
        printf("No donor records available.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nDonor ID: %d\n", donors[i].id);
        printf("Name: %s\n", donors[i].name);
        printf("Blood Group: %s\n", donors[i].bloodGroup);
        printf("City: %s\n", donors[i].city);
    }
}

void searchByBloodGroup() {
    char group[5];
    int found = 0;

    printf("\nEnter Blood Group to Search: ");
    scanf("%4s", group);

    printf("\n--- Search Results ---\n");

    for (int i = 0; i < count; i++) {
        if (strcmp(donors[i].bloodGroup, group) == 0) {
            printf("Name: %s | ID: %d | City: %s\n",
                   donors[i].name,
                   donors[i].id,
                   donors[i].city);

            found = 1;
        }
    }

    if (!found) {
        printf("No matching donor found.\n");
    }
}

void showStatistics() {
    int total = count;

    printf("\n--- Camp Statistics ---\n");
    printf("Total Registered Donors: %d\n", total);

    char groups[][5] = {
        "A+", "A-", "B+", "B-",
        "AB+", "AB-", "O+", "O-"
    };

    for (int i = 0; i < 8; i++) {
        int groupCount = 0;

        for (int j = 0; j < count; j++) {
            if (strcmp(donors[j].bloodGroup, groups[i]) == 0) {
                groupCount++;
            }
        }

        printf("%s : %d donors\n", groups[i], groupCount);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n===== Community Blood Camp Manager =====\n");
        printf("1. Register Donor\n");
        printf("2. View All Donors\n");
        printf("3. Search by Blood Group\n");
        printf("4. View Statistics\n");
        printf("5. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Enter a number.\n");

            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                registerDonor();
                break;

            case 2:
                viewDonors();
                break;

            case 3:
                searchByBloodGroup();
                break;

            case 4:
                showStatistics();
                break;

            case 5:
                printf("Thank you for using the system!\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}
