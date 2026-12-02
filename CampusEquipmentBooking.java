import java.util.ArrayList;
import java.util.Scanner;

class Equipment {
    String name;
    boolean available;

    Equipment(String name) {
        this.name = name;
        this.available = true;
    }
}

public class CampusEquipmentBooking {

    static ArrayList<Equipment> equipmentList = new ArrayList<>();
    static Scanner sc = new Scanner(System.in);

    static void addEquipment() {
        equipmentList.add(new Equipment("Projector"));
        equipmentList.add(new Equipment("Laptop"));
        equipmentList.add(new Equipment("Camera"));
        equipmentList.add(new Equipment("Speaker"));
        equipmentList.add(new Equipment("Microphone"));
    }

    static void viewEquipment() {
        System.out.println("\n--- Equipment List ---");

        for (int i = 0; i < equipmentList.size(); i++) {
            Equipment e = equipmentList.get(i);

            System.out.println((i + 1) + ". " + e.name
                    + " - " + (e.available ? "Available" : "Booked"));
        }
    }

    static void bookEquipment() {
        viewEquipment();

        System.out.print("\nEnter equipment number: ");

        if (!sc.hasNextInt()) {
            System.out.println("Please enter a valid number.");
            sc.nextLine();
            return;
        }

        int choice = sc.nextInt();
        sc.nextLine();

        if (choice < 1 || choice > equipmentList.size()) {
            System.out.println("Invalid equipment number.");
            return;
        }

        Equipment e = equipmentList.get(choice - 1);

        if (e.available) {
            e.available = false;
            System.out.println(e.name + " booked successfully!");
        } else {
            System.out.println("This equipment is already booked.");
        }
    }

    static void returnEquipment() {
        viewEquipment();

        System.out.print("\nEnter equipment number to return: ");

        if (!sc.hasNextInt()) {
            System.out.println("Please enter a valid number.");
            sc.nextLine();
            return;
        }

        int choice = sc.nextInt();
        sc.nextLine();

        if (choice < 1 || choice > equipmentList.size()) {
            System.out.println("Invalid equipment number.");
            return;
        }

        Equipment e = equipmentList.get(choice - 1);

        if (!e.available) {
            e.available = true;
            System.out.println(e.name + " returned successfully!");
        } else {
            System.out.println("This equipment was not booked.");
        }
    }

    public static void main(String[] args) {

        addEquipment();

        while (true) {
            System.out.println("\n===== Campus Equipment Booking =====");
            System.out.println("1. View Equipment");
            System.out.println("2. Book Equipment");
            System.out.println("3. Return Equipment");
            System.out.println("4. Exit");

            System.out.print("Enter your choice: ");

            if (!sc.hasNextInt()) {
                System.out.println("Please enter a valid choice.");
                sc.nextLine();
                continue;
            }

            int choice = sc.nextInt();
            sc.nextLine();

            switch (choice) {
                case 1:
                    viewEquipment();
                    break;

                case 2:
                    bookEquipment();
                    break;

                case 3:
                    returnEquipment();
                    break;

                case 4:
                    System.out.println("Thank you for using the system!");
                    sc.close();
                    return;

                default:
                    System.out.println("Invalid choice. Try again.");
            }
        }
    }
}
