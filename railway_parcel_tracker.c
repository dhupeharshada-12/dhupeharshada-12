#include <stdio.h>
#include <string.h>

#define MAX 100

struct Parcel {
    int trackingID;
    char sender[50];
    char receiver[50];
    char destination[50];
    float weight;
    float charge;
    char status[20];
};

struct Parcel parcels[MAX];
int count = 0;

void addParcel() {
    if (count >= MAX) {
        printf("\nParcel storage is full!\n");
        return;
    }

    struct Parcel p;

    printf("\nEnter Tracking ID: ");
    if (scanf("%d", &p.trackingID) != 1) {
        printf("Invalid ID!\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < count; i++) {
        if (parcels[i].trackingID == p.trackingID) {
            printf("Tracking ID already exists!\n");
            return;
        }
    }

    printf("Enter Sender Name: ");
    scanf(" %49[^\n]", p.sender);

    printf("Enter Receiver Name: ");
    scanf(" %49[^\n]", p.receiver);

    printf("Enter Destination: ");
    scanf(" %49[^\n]", p.destination);

    printf("Enter Parcel Weight (kg): ");
    if (scanf("%f", &p.weight) != 1 || p.weight <= 0) {
        printf("Invalid weight!\n");
        while (getchar() != '\n');
        return;
    }

    p.charge = p.weight * 50;
    strcpy(p.status, "Booked");

    parcels[count] = p;
    count++;

    printf("\nParcel booked successfully!\n");
    printf("Tracking ID: %d\n", p.trackingID);
    printf("Delivery Charge: Rs. %.2f\n", p.charge);
}

void viewParcels() {
    if (count == 0) {
        printf("\nNo parcel records found!\n");
        return;
    }

    printf("\n===== PARCEL RECORDS =====\n");

    for (int i = 0; i < count; i++) {
        printf("\nTracking ID: %d\n", parcels[i].trackingID);
        printf("Sender: %s\n", parcels[i].sender);
        printf("Receiver: %s\n", parcels[i].receiver);
        printf("Destination: %s\n", parcels[i].destination);
        printf("Weight: %.2f kg\n", parcels[i].weight);
        printf("Charge: Rs. %.2f\n", parcels[i].charge);
        printf("Status: %s\n", parcels[i].status);
    }
}

void searchParcel() {
    int id, found = 0;

    printf("\nEnter Tracking ID: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (parcels[i].trackingID == id) {
            printf("\nParcel Found!\n");
            printf("Receiver: %s\n", parcels[i].receiver);
            printf("Destination: %s\n", parcels[i].destination);
            printf("Status: %s\n", parcels[i].status);

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nParcel not found!\n");
    }
}

void updateStatus() {
    int id, choice, found = 0;

    printf("\nEnter Tracking ID: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (parcels[i].trackingID == id) {
            printf("\n1. Booked\n");
            printf("2. In Transit\n");
            printf("3. Delivered\n");

            printf("Select New Status: ");
            scanf("%d", &choice);

            switch (choice) {
                case 1:
                    strcpy(parcels[i].status, "Booked");
                    break;
                case 2:
                    strcpy(parcels[i].status, "In Transit");
                    break;
                case 3:
                    strcpy(parcels[i].status, "Delivered");
                    break;
                default:
                    printf("Invalid choice!\n");
                    return;
            }

            printf("Parcel status updated successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Parcel not found!\n");
    }
}

void calculateRevenue() {
    float total = 0;

    for (int i = 0; i < count; i++) {
        total += parcels[i].charge;
    }

    printf("\nTotal Parcels: %d\n", count);
    printf("Total Booking Revenue: Rs. %.2f\n", total);
}

int main() {
    int choice;

    do {
        printf("\n===== RAILWAY PARCEL TRACKER =====\n");
        printf("1. Book New Parcel\n");
        printf("2. View All Parcels\n");
        printf("3. Search Parcel\n");
        printf("4. Update Parcel Status\n");
        printf("5. Calculate Total Revenue\n");
        printf("6. Exit\n");

        printf("\nEnter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addParcel();
                break;
            case 2:
                viewParcels();
                break;
            case 3:
                searchParcel();
                break;
            case 4:
                updateStatus();
                break;
            case 5:
                calculateRevenue();
                break;
            case 6:
                printf("\nThank you for using the system!\n");
                break;
            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 6);

    return 0;
}
