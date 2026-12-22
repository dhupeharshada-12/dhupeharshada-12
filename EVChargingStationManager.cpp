#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <limits>
using namespace std;

class ChargingSession {
public:
    string vehicleNumber;
    string stationName;
    string date;
    double units;
    double rate;

    double calculateCost() const {
        return units * rate;
    }
};

vector<ChargingSession> sessions;

const string FILE_NAME = "charging_records.txt";

void saveRecords() {
    ofstream file(FILE_NAME);

    for (const auto& s : sessions) {
        file << s.vehicleNumber << "|"
             << s.stationName << "|"
             << s.date << "|"
             << s.units << "|"
             << s.rate << "\n";
    }

    file.close();
}

void loadRecords() {
    ifstream file(FILE_NAME);
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        ChargingSession s;
        string unitsText, rateText;

        if (getline(ss, s.vehicleNumber, '|') &&
            getline(ss, s.stationName, '|') &&
            getline(ss, s.date, '|') &&
            getline(ss, unitsText, '|') &&
            getline(ss, rateText)) {

            try {
                size_t p1, p2;
                s.units = stod(unitsText, &p1);
                s.rate = stod(rateText, &p2);

                if (p1 != unitsText.size() ||
                    p2 != rateText.size() ||
                    s.units <= 0 || s.rate <= 0) {
                    continue;
                }

                sessions.push_back(s);
            }
            catch (...) {
                continue;
            }
        }
    }

    file.close();
}

string getText(string message) {
    string value;

    while (true) {
        cout << message;
        getline(cin, value);

        if (!value.empty() && value.find('|') == string::npos)
            return value;

        cout << "Invalid input. Try again.\n";
    }
}

double getPositiveNumber(string message) {
    double value;

    while (true) {
        cout << message;

        if (cin >> value && value > 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Enter a valid positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void addSession() {
    ChargingSession s;

    cout << "\n--- Add Charging Session ---\n";

    s.vehicleNumber = getText("Vehicle Number: ");
    s.stationName = getText("Charging Station: ");
    s.date = getText("Date (DD-MM-YYYY): ");

    s.units = getPositiveNumber("Electricity Used (kWh): ");
    s.rate = getPositiveNumber("Rate Per Unit: ");

    sessions.push_back(s);
    saveRecords();

    cout << "\nCharging session saved successfully!\n";
    cout << "Total Cost: Rs. "
         << fixed << setprecision(2)
         << s.calculateCost() << "\n";
}

void viewSessions() {
    cout << "\n--- All Charging Records ---\n";

    if (sessions.empty()) {
        cout << "No records available.\n";
        return;
    }

    cout << left
         << setw(15) << "Vehicle"
         << setw(20) << "Station"
         << setw(15) << "Date"
         << setw(12) << "Units"
         << setw(12) << "Cost" << "\n";

    cout << string(74, '-') << "\n";

    for (const auto& s : sessions) {
        cout << left
             << setw(15) << s.vehicleNumber
             << setw(20) << s.stationName
             << setw(15) << s.date
             << setw(12) << s.units
             << "Rs. " << fixed << setprecision(2)
             << s.calculateCost() << "\n";
    }
}

void searchVehicle() {
    string number = getText("\nEnter Vehicle Number: ");
    bool found = false;

    for (const auto& s : sessions) {
        if (s.vehicleNumber == number) {
            cout << "\nVehicle: " << s.vehicleNumber
                 << "\nStation: " << s.stationName
                 << "\nDate: " << s.date
                 << "\nEnergy Used: " << s.units << " kWh"
                 << "\nTotal Cost: Rs. "
                 << fixed << setprecision(2)
                 << s.calculateCost() << "\n";

            found = true;
        }
    }

    if (!found)
        cout << "No charging record found.\n";
}

void generateReport() {
    double totalUnits = 0;
    double totalRevenue = 0;

    cout << "\n--- Charging Station Report ---\n";

    if (sessions.empty()) {
        cout << "No records available.\n";
        return;
    }

    for (const auto& s : sessions) {
        totalUnits += s.units;
        totalRevenue += s.calculateCost();
    }

    cout << "Total Sessions: " << sessions.size() << "\n";
    cout << "Total Electricity Used: "
         << totalUnits << " kWh\n";

    cout << "Total Revenue: Rs. "
         << fixed << setprecision(2)
         << totalRevenue << "\n";

    cout << "\n--- Station-wise Summary ---\n";

    vector<string> processed;

    for (const auto& s : sessions) {
        bool alreadyProcessed = false;

        for (const string& name : processed) {
            if (name == s.stationName) {
                alreadyProcessed = true;
                break;
            }
        }

        if (alreadyProcessed)
            continue;

        processed.push_back(s.stationName);

        double stationUnits = 0;
        int count = 0;

        for (const auto& record : sessions) {
            if (record.stationName == s.stationName) {
                stationUnits += record.units;
                count++;
            }
        }

        cout << "\nStation: " << s.stationName
             << "\nSessions: " << count
             << "\nEnergy Used: " << stationUnits
             << " kWh\n";
    }
}

int main() {
    loadRecords();

    int choice;

    do {
        cout << "\n===== EV CHARGING STATION MANAGER =====\n";
        cout << "1. Add Charging Session\n";
        cout << "2. View All Records\n";
        cout << "3. Search Vehicle Record\n";
        cout << "4. Generate Charging Report\n";
        cout << "5. Exit\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid choice. Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                addSession();
                break;

            case 2:
                viewSessions();
                break;

            case 3:
                searchVehicle();
                break;

            case 4:
                generateReport();
                break;

            case 5:
                saveRecords();
                cout << "Thank you for using the system!\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
