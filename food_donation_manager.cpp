#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Donation {
    int id;
    string foodName;
    string donorName;
    double quantity;
};

class FoodDonationManager {
private:
    vector<Donation> donations;

public:
    void addDonation() {
        Donation d;

        cout << "\n--- Add Food Donation ---\n";

        cout << "Enter Donation ID: ";
        if (!(cin >> d.id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        for (const auto &item : donations) {
            if (item.id == d.id) {
                cout << "Donation ID already exists!\n";
                return;
            }
        }

        cin.ignore();

        cout << "Enter Food Name: ";
        getline(cin, d.foodName);

        cout << "Enter Donor Name: ";
        getline(cin, d.donorName);

        cout << "Enter Quantity (kg): ";
        if (!(cin >> d.quantity) || d.quantity <= 0) {
            cout << "Invalid quantity!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        donations.push_back(d);

        cout << "\nDonation added successfully!\n";
    }

    void viewDonations() {
        cout << "\n--- All Food Donations ---\n";

        if (donations.empty()) {
            cout << "No donation records found.\n";
            return;
        }

        for (const auto &d : donations) {
            cout << "\nDonation ID: " << d.id;
            cout << "\nFood Name: " << d.foodName;
            cout << "\nDonor Name: " << d.donorName;
            cout << "\nQuantity: " << d.quantity << " kg\n";
        }
    }

    void searchDonation() {
        string name;
        bool found = false;

        cin.ignore();

        cout << "\nEnter food name to search: ";
        getline(cin, name);

        for (const auto &d : donations) {
            if (d.foodName == name) {
                cout << "\nDonation Found!";
                cout << "\nID: " << d.id;
                cout << "\nFood: " << d.foodName;
                cout << "\nDonor: " << d.donorName;
                cout << "\nQuantity: " << d.quantity << " kg\n";

                found = true;
            }
        }

        if (!found) {
            cout << "Donation not found.\n";
        }
    }

    void updateQuantity() {
        int id;
        cout << "\nEnter Donation ID: ";

        if (!(cin >> id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        for (auto &d : donations) {
            if (d.id == id) {
                double newQuantity;

                cout << "Enter New Quantity (kg): ";

                if (!(cin >> newQuantity) || newQuantity <= 0) {
                    cout << "Invalid quantity!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    return;
                }

                d.quantity = newQuantity;

                cout << "Quantity updated successfully!\n";
                return;
            }
        }

        cout << "Donation ID not found.\n";
    }

    void showStatistics() {
        double total = 0;

        for (const auto &d : donations) {
            total += d.quantity;
        }

        cout << "\n--- Donation Statistics ---\n";
        cout << "Total Donation Records: " << donations.size();
        cout << "\nTotal Food Quantity: "
             << fixed << setprecision(2) << total << " kg\n";
    }

    void deleteDonation() {
        int id;

        cout << "\nEnter Donation ID to delete: ";

        if (!(cin >> id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        for (auto it = donations.begin(); it != donations.end(); ++it) {
            if (it->id == id) {
                donations.erase(it);
                cout << "Donation deleted successfully!\n";
                return;
            }
        }

        cout << "Donation not found.\n";
    }
};

int main() {
    FoodDonationManager manager;
    int choice;

    while (true) {
        cout << "\n===== Smart Food Donation Manager =====\n";
        cout << "1. Add Donation\n";
        cout << "2. View Donations\n";
        cout << "3. Search Donation\n";
        cout << "4. Update Quantity\n";
        cout << "5. View Statistics\n";
        cout << "6. Delete Donation\n";
        cout << "7. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cout << "Please enter a valid number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                manager.addDonation();
                break;

            case 2:
                manager.viewDonations();
                break;

            case 3:
                manager.searchDonation();
                break;

            case 4:
                manager.updateQuantity();
                break;

            case 5:
                manager.showStatistics();
                break;

            case 6:
                manager.deleteDonation();
                break;

            case 7:
                cout << "Thank you for using the system!\n";
                return 0;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    }
}
