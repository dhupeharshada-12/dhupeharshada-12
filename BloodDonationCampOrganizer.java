import java.util.ArrayList;
import java.util.Scanner;

class Donor {
    int id;
    String name;
    String bloodGroup;
    String contact;

    Donor(int id, String name, String bloodGroup, String contact) {
        this.id = id;
        this.name = name;
        this.bloodGroup = bloodGroup;
        this.contact = contact;
    }

    void display() {
        System.out.println("\nDonor ID: " + id);
        System.out.println("Name: " + name);
        System.out.println("Blood Group: " + bloodGroup);
        System.out.println("Contact: " + contact);
    }
}

public class BloodDonationCampOrganizer {

    static ArrayList<Donor> donors = new ArrayList<>();
    static Scanner sc = new Scanner(System.in);

    static void registerDonor() {
        System.out.print("Enter Donor ID: ");
        int id = sc.nextInt();
        sc.nextLine();

        for (Donor d : donors) {
            if (d.id == id) {
                System.out.println("Donor ID already exists!");
                return;
            }
        }

        System.out.print("Enter Name: ");
        String name = sc.nextLine().trim();

        System.out.print("Enter Blood Group: ");
        String bloodGroup = sc.nextLine().trim().toUpperCase();

        System.out.print("Enter Contact Number: ");
        String contact = sc.nextLine().trim();

        if (name.isEmpty() || bloodGroup.isEmpty()
                || !contact.matches("[0-9]{10}")) {
            System.out.println("Invalid details! Please try again.");
            return;
        }

        donors.add(new Donor(id, name, bloodGroup, contact));
        System.out.println("Donor registered successfully!");
    }

    static void viewDonors() {
        if (donors.isEmpty()) {
            System.out.println("No donor records found.");
            return;
        }

        for (Donor d : donors) {
            d.display();
        }
    }

    static void searchByBloodGroup() {
        sc.nextLine();

        System.out.print("Enter Blood Group to Search: ");
        String group = sc.nextLine().trim().toUpperCase();

        boolean found = false;

        for (Donor d : donors) {
            if (d.bloodGroup.equalsIgnoreCase(group)) {
                d.display();
                found = true;
            }
        }

        if (!found) {
            System.out.println("No matching donor found.");
        }
    }

    static void totalDonors() {
        System.out.println("Total Registered Donors: " + donors.size());
    }

    public static void main(String[] args) {

        int choice;

        do {
            System.out.println("\n===== BLOOD DONATION CAMP ORGANIZER =====");
            System.out.println("1. Register Donor");
            System.out.println("2. View All Donors");
            System.out.println("3. Search by Blood Group");
            System.out.println("4. Total Donors");
            System.out.println("5. Exit");

            System.out.print("Enter Your Choice: ");

            if (!sc.hasNextInt()) {
                System.out.println("Please enter a valid number.");
                sc.nextLine();
                continue;
            }

            choice = sc.nextInt();

            switch (choice) {
                case 1:
                    registerDonor();
                    break;

                case 2:
                    viewDonors();
                    break;

                case 3:
                    searchByBloodGroup();
                    break;

                case 4:
                    totalDonors();
                    break;

                case 5:
                    System.out.println("Thank you for using the system!");
                    break;

                default:
                    System.out.println("Invalid choice!");
            }

        } while (choice != 5);

        sc.close();
    }
}
