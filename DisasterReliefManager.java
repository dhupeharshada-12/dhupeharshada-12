import java.util.ArrayList;
import java.util.Scanner;

class ReliefItem {
    int id;
    String name;
    int quantity;
    String unit;

    ReliefItem(int id, String name, int quantity, String unit) {
        this.id = id;
        this.name = name;
        this.quantity = quantity;
        this.unit = unit;
    }
}

public class DisasterReliefManager {

    static ArrayList<ReliefItem> inventory = new ArrayList<>();
    static Scanner sc = new Scanner(System.in);
    static int nextId = 1;

    static int readInt(String message) {
        while (true) {
            System.out.print(message);

            if (sc.hasNextInt()) {
                int value = sc.nextInt();
                sc.nextLine();
                return value;
            }

            System.out.println("Please enter a valid number.");
            sc.nextLine();
        }
    }

    static String readText(String message) {
        while (true) {
            System.out.print(message);
            String value = sc.nextLine().trim();

            if (!value.isEmpty()) {
                return value;
            }

            System.out.println("Input cannot be empty.");
        }
    }

    static void addResource() {
        System.out.println("\n--- Add Relief Resource ---");

        String name = readText("Resource Name: ");

        int quantity;

        do {
            quantity = readInt("Quantity: ");

            if (quantity <= 0) {
                System.out.println("Quantity must be positive.");
            }
        } while (quantity <= 0);

        String unit = readText("Unit (packs, bottles, kg): ");

        ReliefItem item = new ReliefItem(
            nextId++, name, quantity, unit
        );

        inventory.add(item);

        System.out.println("Resource added successfully!");
    }

    static void viewResources() {
        System.out.println("\n--- Available Resources ---");

        if (inventory.isEmpty()) {
            System.out.println("No resources available.");
            return;
        }

        System.out.printf(
            "%-8s %-22s %-12s %-12s%n",
            "ID", "Resource", "Quantity", "Unit"
        );

        System.out.println("------------------------------------------------");

        for (ReliefItem item : inventory) {
            System.out.printf(
                "%-8d %-22s %-12d %-12s%n",
                item.id, item.name, item.quantity, item.unit
            );
        }
    }

    static ReliefItem findResource(int id) {
        for (ReliefItem item : inventory) {
            if (item.id == id) {
                return item;
            }
        }

        return null;
    }

    static void searchResource() {
        int id = readInt("\nEnter Resource ID: ");

        ReliefItem item = findResource(id);

        if (item != null) {
            System.out.println("\nResource Found!");
            System.out.println("Name: " + item.name);
            System.out.println("Quantity: " + item.quantity);
            System.out.println("Unit: " + item.unit);
        } else {
            System.out.println("Resource not found.");
        }
    }

    static void distributeResource() {
        System.out.println("\n--- Distribute Relief Resource ---");

        int id = readInt("Enter Resource ID: ");

        ReliefItem item = findResource(id);

        if (item == null) {
            System.out.println("Resource not found.");
            return;
        }

        int amount = readInt("Enter distribution quantity: ");

        if (amount <= 0) {
            System.out.println("Quantity must be positive.");
        } else if (amount > item.quantity) {
            System.out.println("Insufficient stock!");
        } else {
            item.quantity -= amount;

            System.out.println("Distribution recorded successfully!");
            System.out.println("Remaining Stock: " + item.quantity);
        }
    }

    static void generateReport() {
        System.out.println("\n--- Relief Resource Report ---");

        if (inventory.isEmpty()) {
            System.out.println("No inventory data available.");
            return;
        }

        int totalTypes = inventory.size();
        int totalQuantity = 0;
        int lowStock = 0;

        for (ReliefItem item : inventory) {
            totalQuantity += item.quantity;

            if (item.quantity <= 10) {
                lowStock++;
            }
        }

        System.out.println("Resource Types: " + totalTypes);
        System.out.println("Total Available Quantity: " + totalQuantity);
        System.out.println("Low Stock Items: " + lowStock);
    }

    public static void main(String[] args) {

        int choice;

        do {
            System.out.println("\n================================");
            System.out.println(" DISASTER RELIEF RESOURCE MANAGER");
            System.out.println("================================");
            System.out.println("1. Add Resource");
            System.out.println("2. View Resources");
            System.out.println("3. Search Resource");
            System.out.println("4. Distribute Resource");
            System.out.println("5. Generate Report");
            System.out.println("6. Exit");

            choice = readInt("Enter your choice: ");

            switch (choice) {
                case 1:
                    addResource();
                    break;

                case 2:
                    viewResources();
                    break;

                case 3:
                    searchResource();
                    break;

                case 4:
                    distributeResource();
                    break;

                case 5:
                    generateReport();
                    break;

                case 6:
                    System.out.println("Thank you for using the system!");
                    break;

                default:
                    System.out.println("Invalid choice. Try again.");
            }

        } while (choice != 6);

        sc.close();
    }
}
