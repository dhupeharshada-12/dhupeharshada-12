#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

struct Route {
    int id;
    string busName;
    string start;
    string destination;
    int fare;
};

class RoutePlanner {
private:
    vector<Route> routes;
    int nextId = 1;

public:
    void addRoute() {
        Route r;
        r.id = nextId++;

        cout << "Enter bus name/number: ";
        getline(cin, r.busName);

        cout << "Enter starting stop: ";
        getline(cin, r.start);

        cout << "Enter destination: ";
        getline(cin, r.destination);

        cout << "Enter fare (Rs.): ";
        if (!(cin >> r.fare) || r.fare < 0) {
            cout << "Invalid fare!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            nextId--;
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        routes.push_back(r);
        cout << "Route added successfully!\n";
    }

    void displayRoutes() const {
        if (routes.empty()) {
            cout << "No routes available.\n";
            return;
        }

        cout << "\n--- Available Routes ---\n";

        for (const Route& r : routes) {
            cout << "\nRoute ID: " << r.id
                 << "\nBus: " << r.busName
                 << "\nFrom: " << r.start
                 << "\nTo: " << r.destination
                 << "\nFare: Rs. " << r.fare << "\n";
        }
    }

    void searchRoute() const {
        string from, to;

        cout << "Enter starting stop: ";
        getline(cin, from);

        cout << "Enter destination: ";
        getline(cin, to);

        bool found = false;

        for (const Route& r : routes) {
            if (r.start == from && r.destination == to) {
                cout << "\nRoute Found!\n";
                cout << "Bus: " << r.busName << "\n";
                cout << "From: " << r.start << "\n";
                cout << "To: " << r.destination << "\n";
                cout << "Fare: Rs. " << r.fare << "\n";
                found = true;
            }
        }

        if (!found)
            cout << "No direct route found.\n";
    }

    void searchByStop() const {
        string stop;
        cout << "Enter stop name: ";
        getline(cin, stop);

        bool found = false;

        for (const Route& r : routes) {
            if (r.start == stop || r.destination == stop) {
                cout << "\nBus: " << r.busName
                     << " | " << r.start
                     << " -> " << r.destination
                     << " | Fare: Rs. " << r.fare << "\n";
                found = true;
            }
        }

        if (!found)
            cout << "No routes found for this stop.\n";
    }
};

int main() {
    RoutePlanner planner;
    int choice;

    while (true) {
        cout << "\n===== Public Transport Route Planner =====\n";
        cout << "1. Add Route\n";
        cout << "2. View All Routes\n";
        cout << "3. Search Direct Route\n";
        cout << "4. Search by Stop\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                planner.addRoute();
                break;

            case 2:
                planner.displayRoutes();
                break;

            case 3:
                planner.searchRoute();
                break;

            case 4:
                planner.searchByStop();
                break;

            case 5:
                cout << "Program closed.\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}
