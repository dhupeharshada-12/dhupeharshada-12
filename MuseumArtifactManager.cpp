#include <iostream>
#include <vector>
#include <iomanip>
#include <limits>
using namespace std;

class Artifact {
public:
    int id;
    string name;
    string category;
    string historicalPeriod;
    string location;
    string condition;

    Artifact(int i, string n, string c, string p,
             string l, string con) {
        id = i;
        name = n;
        category = c;
        historicalPeriod = p;
        location = l;
        condition = con;
    }

    void display() const {
        cout << "\nArtifact ID: " << id;
        cout << "\nName: " << name;
        cout << "\nCategory: " << category;
        cout << "\nHistorical Period: " << historicalPeriod;
        cout << "\nLocation: " << location;
        cout << "\nCondition: " << condition << "\n";
    }
};

vector<Artifact> artifacts;
int nextId = 1;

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

int getNumber(string message) {
    int value;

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

void addArtifact() {
    cout << "\n--- Add New Artifact ---\n";

    string name = getText("Artifact Name: ");
    string category = getText("Category: ");
    string period = getText("Historical Period: ");
    string location = getText("Museum Location: ");
    string condition = getText("Preservation Condition: ");

    artifacts.emplace_back(
        nextId++, name, category, period, location, condition
    );

    cout << "\nArtifact added successfully!\n";
}

void viewArtifacts() {
    cout << "\n--- Museum Artifact Collection ---\n";

    if (artifacts.empty()) {
        cout << "No artifacts registered.\n";
        return;
    }

    for (const auto& artifact : artifacts) {
        artifact.display();
        cout << "-----------------------------\n";
    }
}

void searchArtifact() {
    int id = getNumber("Enter Artifact ID: ");

    for (const auto& artifact : artifacts) {
        if (artifact.id == id) {
            cout << "\nArtifact Found!\n";
            artifact.display();
            return;
        }
    }

    cout << "Artifact not found.\n";
}

void updateCondition() {
    int id = getNumber("Enter Artifact ID: ");

    for (auto& artifact : artifacts) {
        if (artifact.id == id) {
            cout << "\n1. Excellent\n";
            cout << "2. Good\n";
            cout << "3. Needs Attention\n";

            int choice = getNumber("Select Condition: ");

            switch (choice) {
                case 1:
                    artifact.condition = "Excellent";
                    break;

                case 2:
                    artifact.condition = "Good";
                    break;

                case 3:
                    artifact.condition = "Needs Attention";
                    break;

                default:
                    cout << "Invalid selection!\n";
                    return;
            }

            cout << "Condition updated successfully!\n";
            return;
        }
    }

    cout << "Artifact not found.\n";
}

void searchByCategory() {
    string category = getText("Enter Category: ");
    bool found = false;

    for (const auto& artifact : artifacts) {
        if (artifact.category == category) {
            artifact.display();
            found = true;
        }
    }

    if (!found)
        cout << "No artifacts found in this category.\n";
}

void generateReport() {
    cout << "\n--- Museum Collection Report ---\n";

    int excellent = 0;
    int good = 0;
    int attention = 0;

    for (const auto& artifact : artifacts) {
        if (artifact.condition == "Excellent")
            excellent++;

        else if (artifact.condition == "Good")
            good++;

        else if (artifact.condition == "Needs Attention")
            attention++;
    }

    cout << "Total Artifacts: " << artifacts.size() << "\n";
    cout << "Excellent Condition: " << excellent << "\n";
    cout << "Good Condition: " << good << "\n";
    cout << "Needs Attention: " << attention << "\n";
}

int main() {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << " MUSEUM ARTIFACT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Add Artifact\n";
        cout << "2. View All Artifacts\n";
        cout << "3. Search Artifact by ID\n";
        cout << "4. Update Preservation Condition\n";
        cout << "5. Search by Category\n";
        cout << "6. Generate Collection Report\n";
        cout << "7. Exit\n";

        choice = getNumber("Enter your choice: ");

        switch (choice) {
            case 1:
                addArtifact();
                break;

            case 2:
                viewArtifacts();
                break;

            case 3:
                searchArtifact();
                break;

            case 4:
                updateCondition();
                break;

            case 5:
                searchByCategory();
                break;

            case 6:
                generateReport();
                break;

            case 7:
                cout << "Thank you for using the system!\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 7);

    return 0;
}
