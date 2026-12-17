#include <stdio.h>
#include <string.h>

#define MAX 100

struct Equipment {
    int id;
    char name[50];
    float dailyRate;
    int available;
};

struct Rental {
    int equipmentID;
    char farmerName[50];
    int days;
    float totalCost;
};

struct Equipment equipment[MAX];
struct Rental rentals[MAX];

int equipmentCount = 0;
int rentalCount = 0;

void addEquipment() {
    if (equipmentCount >= MAX) {
        printf("\nEquipment storage is full!\n");
        return;
    }

    struct Equipment e;

    printf("\nEnter Equipment ID: ");
    if (scanf("%d", &e.id) != 1) {
        printf("Invalid ID!\n");
        return;
    }

    for (int i = 0; i < equipmentCount; i++) {
        if (equipment[i].id == e.id) {
            printf("Equipment ID already exists!\n");
            return;
        }
    }

    printf("Enter Equipment Name: ");
    scanf(" %49[^\n]", e.name);

    printf("Enter Daily Rental Rate: ");
    if (scanf("%f", &e.dailyRate) != 1 || e.dailyRate <= 0) {
        printf("Invalid rental rate!\n");
        return;
    }

    e.available = 1;

    equipment[equipmentCount++] = e;

    printf("\nEquipment added successfully!\n");
}

void viewEquipment() {
    if (equipmentCount == 0) {
        printf("\nNo equipment available.\n");
        return;
    }

    printf("\n===== EQUIPMENT LIST =====\n");

    for (int i = 0; i < equipmentCount; i++) {
        printf("\nID: %d\n", equipment[i].id);
        printf("Name: %s\n", equipment[i].name);
       
