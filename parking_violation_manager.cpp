#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Violation {
    int id;
    string vehicleNumber;
    string ownerName;
    string violationType;
    double fine;
    bool paid;
};

class ParkingViolationManager {
private:
    vector<Violation> records;

public:

    void addViolation() {
        Violation v;

        cout << "\n--- Register Parking Violation ---\n";

        cout << "Enter Violation ID: ";
        if (!(cin >> v.id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        for (const auto &r : records) {
            if (r.id == v.id) {
                cout << "Violation ID already exists!\n";
                return;
            }
        }

        cin.ignore();

        cout << "Enter Vehicle Number: ";
        getline(cin, v.vehicleNumber);

        cout << "Enter Owner Name: ";
        getline(cin, v.ownerName);

        cout << "Enter Violation Type: ";
        getline(cin, v.violationType);

        cout << "Enter Fine Amount: ";

        if (!(cin >> v.fine) || v.fine <= 0) {
            cout << "Invalid fine amount!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        v.paid = false;

        records.push_back(v);

        cout << "\nViolation registered successfully!\n";
    }

    void viewRecords() {
        cout << "\n--- Parking Violation Records ---\n";

        if (records.empty()) {
            cout << "No records available.\n";
            return;
        }

        for (const auto &r : records) {
            cout << "\nViolation ID: " << r.id;
            cout << "\nVehicle Number: " << r.vehicleNumber;
            cout << "\nOwner Name: " << r.ownerName;
            cout << "\nViolation: " << r.violationType;
            cout << "\nFine: Rs. " << fixed
                 << setprecision(2) << r.fine;
            cout << "\nPayment: "
                 << (r.paid ? "Paid" : "Pending") << "\n";
        }
    }

    void searchVehicle() {
        string number;

        cin.ignore();

        cout << "\nEnter Vehicle Number: ";
        getline(cin, number);

        bool found = false;

        for (const auto &r : records) {
            if (r.vehicleNumber == number) {
                cout << "\nRecord Found!";
                cout << "\nOwner: " << r.ownerName;
                cout << "\nViolation: " << r.violationType;
                cout << "\nFine: Rs. " << r.fine;
                cout << "\nPayment: "
                     << (r.paid ? "Paid" : "Pending") << "\n";

                found = true;
            }
        }

        if (!found) {
            cout << "Vehicle record not found.\n";
        }
    }

    void updatePayment() {
        int id;

        cout << "\nEnter Violation ID: ";

        if (!(cin >> id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        for (auto &r : records) {
            if (r.id == id) {
                r.paid = true;
                cout << "Payment status updated successfully!\n";
                return;
            }
        }

        cout << "Violation ID not found.\n";
    }

    void showStatistics() {
        double totalFine = 0;
        double pendingFine = 0;
        double paidFine = 0;

        for (const auto &r : records) {
            totalFine += r.fine;

            if (r.paid) {
                paidFine += r.fine;
            } else {
                pendingFine += r.fine;
            }
        }

        cout << "\n--- Parking Statistics ---\n";
        cout << "Total Records: " << records.size() << "\n";
        cout << "Total Fine: Rs. " << totalFine << "\n";
        cout << "Paid Fine: Rs. " << paidFine << "\n";
        cout << "Pending Fine: Rs. " << pendingFine << "\n";
    }

    void deleteRecord() {
        int id;

        cout << "\nEnter Violation ID to delete: ";

        if (!(cin >> id)) {
            cout << "Invalid ID!\n";
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }

        for (auto it = records.begin(); it != records.end(); ++it) {
            if (it->id == id) {
                records.erase(it);
                cout << "Record deleted successfully!\n";
                return;
            }
        }

        cout << "Record not found.\n";
    }
};

int main() {
    ParkingViolationManager manager;
    int choice;

    while (true) {
        cout << "\n===== Parking Violation Manager =====\n";
        cout << "1. Register Violation\n";
        cout << "2. View All Records\n";
        cout << "3. Search Vehicle\n";
        cout << "4. Update Payment Status\n";
        cout << "5. View Statistics\n";
        cout << "6. Delete Record\n";
        cout << "7. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                manager.addViolation();
                break;

            case 2:
                manager.viewRecords();
                break;

            case 3:
                manager.searchVehicle();
                break;

            case 4:
                manager.updatePayment();
                break;

            case 5:
                manager.showStatistics();
                break;

            case 6:
                manager.deleteRecord();
                break;

            case 7:
                cout << "Thank you for using the system!\n";
                return 0;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    }
}
