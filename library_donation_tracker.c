#include <stdio.h>
#include <string.h>

#define MAX 100

struct Book {
    int id;
    char title[60];
    char donor[50];
    int quantity;
};

struct Book books[MAX];
int count = 0;

void addBook() {
    if (count >= MAX) {
        printf("\nStorage limit reached!\n");
        return;
    }

    struct Book b;

    printf("\n--- Add Book Donation ---\n");

    printf("Enter Book ID: ");
    if (scanf("%d", &b.id) != 1) {
        printf("Invalid ID!\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < count; i++) {
        if (books[i].id == b.id) {
            printf("Book ID already exists!\n");
            return;
        }
    }

    printf("Enter Book Title: ");
    scanf(" %59[^\n]", b.title);

    printf("Enter Donor Name: ");
    scanf(" %49[^\n]", b.donor);

    printf("Enter Quantity: ");
    if (scanf("%d", &b.quantity) != 1 || b.quantity <= 0) {
        printf("Invalid quantity!\n");
        while (getchar() != '\n');
        return;
    }

    books[count] = b;
    count++;

    printf("\nBook donation added successfully!\n");
}

void viewBooks() {
    printf("\n--- Book Donation Records ---\n");

    if (count == 0) {
        printf("No records available.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nBook ID: %d\n", books[i].id);
        printf("Title: %s\n", books[i].title);
        printf("Donor: %s\n", books[i].donor);
        printf("Quantity: %d\n", books[i].quantity);
    }
}

void searchBook() {
    char title[60];
    int found = 0;

    printf("\nEnter book title: ");
    scanf(" %59[^\n]", title);

    for (int i = 0; i < count; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("\nBook Found!\n");
            printf("ID: %d\n", books[i].id);
            printf("Title: %s\n", books[i].title);
            printf("Donor: %s\n", books[i].donor);
            printf("Quantity: %d\n", books[i].quantity);
            found = 1;
        }
    }

    if (!found) {
        printf("Book not found!\n");
    }
}

void updateQuantity() {
    int id;

    printf("\nEnter Book ID: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < count; i++) {
        if (books[i].id == id) {
            int quantity;

            printf("Enter New Quantity: ");

            if (scanf("%d", &quantity) != 1 || quantity <= 0) {
                printf("Invalid quantity!\n");
                while (getchar() != '\n');
                return;
            }

            books[i].quantity = quantity;

            printf("Quantity updated successfully!\n");
            return;
        }
    }

    printf("Book ID not found!\n");
}

void showStatistics() {
    int total = 0;

    for (int i = 0; i < count; i++) {
        total += books[i].quantity;
    }

    printf("\n--- Donation Statistics ---\n");
    printf("Total Donation Records: %d\n", count);
    printf("Total Books Donated: %d\n", total);
}

void deleteBook() {
    int id;

    printf("\nEnter Book ID to delete: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < count; i++) {
        if (books[i].id == id) {

            for (int j = i; j < count - 1; j++) {
                books[j] = books[j + 1];
            }

            count--;

            printf("Donation record deleted successfully!\n");
            return;
        }
    }

    printf("Book ID not found!\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n===== Library Donation Tracker =====\n");
        printf("1. Add Book Donation\n");
        printf("2. View All Books\n");
        printf("3. Search Book\n");
        printf("4. Update Quantity\n");
        printf("5. View Statistics\n");
        printf("6. Delete Record\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                viewBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                updateQuantity();
                break;

            case 5:
                showStatistics();
                break;

            case 6:
                deleteBook();
                break;

            case 7:
                printf("Thank you for using the tracker!\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}
