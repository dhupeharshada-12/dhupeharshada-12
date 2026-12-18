#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

class Product {
public:
    int id;
    string name;
    int quantity;
    string expiryDate;
    double price;

    Product(int i, string n, int q, string date, double p) {
        id = i;
        name = n;
        quantity = q;
        expiryDate = date;
        price = p;
    }

    void display() const {
        cout << "\nProduct ID: " << id;
        cout << "\nName: " << name;
        cout << "\nQuantity: " << quantity;
        cout << "\nExpiry Date: " << expiryDate;
        cout << "\nPrice: Rs. " << fixed << setprecision(2) << price;
        cout << "\n-----------------------------\n";
    }
};

class Warehouse {
private:
    vector<Product> products;

public:
    void addProduct() {
        int id, quantity;
        string name, expiryDate;
        double price;

        cout << "\nEnter Product ID: ";
        cin >> id;

        for (const auto &p : products) {
            if (p.id == id) {
                cout << "Product ID already exists!\n";
                return;
            }
        }

        cin.ignore();

        cout << "Enter Product Name: ";
        getline(cin, name);

        cout << "Enter Quantity: ";
        cin >> quantity;

        cout << "Enter Expiry Date (DD-MM-YYYY): ";
        cin >> expiryDate;

        cout << "Enter Product Price: ";
        cin >> price;

        if (name.empty() || quantity < 0 || price < 0) {
            cout << "Invalid product details!\n";
            return;
        }

        products.emplace_back(id, name, quantity, expiryDate, price);

        cout << "\nProduct added successfully!\n";
    }

    void viewProducts() const {
        if (products.empty()) {
            cout << "\nNo products available!\n";
            return;
        }

        cout << "\n===== WAREHOUSE INVENTORY =====\n";

        for (const auto &p : products) {
            p.display();
        }
    }

    void searchProduct() const {
        int id;

        cout << "\nEnter Product ID: ";
        cin >> id;

        for (const auto &p : products) {
            if (p.id == id) {
                cout << "\nProduct Found!\n";
                p.display();
                return;
            }
        }

        cout << "\nProduct not found!\n";
    }

    void updateStock() {
        int id, quantity;

        cout << "\nEnter Product ID: ";
        cin >> id;

        for (auto &p : products) {
            if (p.id == id) {
                cout << "Enter New Quantity: ";
                cin >> quantity;

                if (quantity < 0) {
                    cout << "Quantity cannot be negative!\n";
                    return;
                }

                p.quantity = quantity;

                cout << "Stock updated successfully!\n";
                return;
            }
        }

        cout << "Product not found!\n";
    }

    void lowStockReport() const {
        bool found = false;

        cout << "\n===== LOW STOCK PRODUCTS =====\n";

        for (const auto &p : products) {
            if (p.quantity <= 5) {
                p.display();
                found = true;
            }
        }

        if (!found) {
            cout << "No low-stock products found.\n";
        }
    }

    void inventoryValue() const {
        double total = 0;

        for (const auto &p : products) {
            total += p.quantity * p.price;
        }

        cout << "\nTotal Inventory Value: Rs. "
             << fixed << setprecision(2) << total << "\n";
    }
};

int main() {
    Warehouse warehouse;
    int choice;

    do {
        cout << "\n===== WAREHOUSE EXPIRY MANAGER =====\n";
        cout << "1. Add Product\n";
        cout << "2. View Products\n";
        cout << "3. Search Product\n";
        cout << "4. Update Stock\n";
        cout << "5. Low Stock Report\n";
        cout << "6. Calculate Inventory Value\n";
        cout << "7. Exit\n";

        cout << "\nEnter Your Choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                warehouse.addProduct();
                break;

            case 2:
                warehouse.viewProducts();
                break;

            case 3:
                warehouse.searchProduct();
                break;

            case 4:
                warehouse.updateStock();
                break;

            case 5:
                warehouse.lowStockReport();
                break;

            case 6:
                warehouse.inventoryValue();
                break;

            case 7:
                cout << "\nThank you for using the system!\n";
                break;

            default:
                cout << "\nInvalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}
