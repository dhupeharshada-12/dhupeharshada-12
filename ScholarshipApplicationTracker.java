import java.util.ArrayList;
import java.util.Scanner;

class Scholarship {
    int id;
    String name;
    String provider;
    double amount;
    String deadline;
    String status;

    Scholarship(int id, String name, String provider,
                double amount, String deadline) {
        this.id = id;
        this.name = name;
        this.provider = provider;
        this.amount = amount;
        this.deadline = deadline;
        this.status = "Pending";
    }

    void display() {
        System.out.println("\nScholarship ID: " + id);
        System.out.println("Name: " + name);
        System.out.println("Provider: " + provider);
        System.out.println("Amount: Rs. " + amount);
        System.out.println("Deadline: " + deadline);
        System.out.println("Status: " + status);
        System.out.println("---------------------------");
    }
}

public class ScholarshipApplicationTracker {

    static ArrayList<Scholarship> applications = new ArrayList<>();
    static Scanner sc = new Scanner(System.in);

    static void addApplication() {
        System.out.print("\nEnter Scholarship ID: ");

        if (!sc.hasNextInt()) {
            System.out.println("Invalid ID!");
            sc.nextLine();
            return;
        }

        int id = sc.nextInt();
        sc.nextLine();

        for (Scholarship s : applications) {
            if (s.id == id) {
                System.out.println("ID already exists!");
                return;
            }
        }

        System.out.print("Enter Scholarship Name: ");
        String name = sc.nextLine().trim();

        System.out.print("Enter Provider Name: ");
        String provider = sc.nextLine().trim();

        System.out.print("Enter Scholarship Amount: ");

        if (!sc.hasNextDouble()) {
            System.out.println("Invalid amount!");
            sc.nextLine();
            return;
        }

        double amount = sc.nextDouble();
        sc.nextLine();

        System.out.print("Enter Application Deadline: ");
        String deadline = sc.nextLine().trim();

        if (name.isEmpty() || provider.isEmpty()
                || deadline.isEmpty() || amount <= 0) {
            System.out.println("Invalid scholarship details!");
            return;
        }

        applications.add(
            new Scholarship(id, name, provider, amount, deadline)
        );

        System.out.println("\nApplication added successfully!");
    }

    static void viewApplications() {
        if (applications.isEmpty()) {
            System.out.println("\nNo applications available.");
            return;
        }

        System.out.println("\n===== SCHOLARSHIP APPLICATIONS =====");

        for (Scholarship s : applications) {
            s.display();
        }
    }

    static void searchApplication() {
        System.out.print("\nEnter Scholarship ID: ");

        if (!sc.hasNextInt()) {
            System.out.println("Invalid ID!");
            sc.nextLine();
            return;
        }

        int id = sc.nextInt();

        for (Scholarship s : applications) {
            if (s.id == id) {
                System.out.println("\nScholarship Found!");
                s.display();
                return;
            }
        }

        System.out.println("Scholarship not found!");
    }

    static void updateStatus() {
        System.out.print("\nEnter Scholarship ID: ");

        if (!sc.hasNextInt()) {
            System.out.println("Invalid ID!");
            sc.nextLine();
            return;
        }

        int id = sc.nextInt();

        for (Scholarship s : applications) {
            if (s.id == id) {

                System.out.println("\n1. Pending");
                System.out.println("2. Submitted");
                System.out.println("3. Approved");
                System.out.println("4. Rejected");

                System.out.print("Select New Status: ");

                if (!sc.hasNextInt()) {
                    System.out.println("Invalid choice!");
                    sc.nextLine();
                    return;
                }

                int choice = sc.nextInt();

                switch (choice) {
                    case 1:
                        s.status = "Pending";
                        break;

                    case 2:
                        s.status = "Submitted";
                        break;

                    case 3:
                        s.status = "Approved";
                        break;

                    case 4:
                        s.status = "Rejected";
                        break;

                    default:
                        System.out.println("Invalid status!");
                        return;
                }

                System.out.println("Status updated successfully!");
                return;
            }
        }

        System.out.println("Scholarship not found!");
    }

    static void showSummary() {
        int pending = 0;
        int submitted = 0;
        int approved = 0;
        int rejected = 0;

        for (Scholarship s : applications) {
            switch (s.status) {
                case "Pending":
                    pending++;
                    break;

                case "Submitted":
                    submitted++;
                    break;

                case "Approved":
                    approved++;
                    break;

                case "Rejected":
                    rejected++;
                    break;
            }
        }

        System.out.println("\n===== APPLICATION SUMMARY =====");
        System.out.println("Total Applications: " + applications.size());
        System.out.println("Pending: " + pending);
        System.out.println("Submitted: " + submitted);
        System.out.println("Approved: " + approved);
        System.out.println("Rejected: " + rejected);
    }

    public static void main(String[] args) {

        int choice = 0;

        do {
            System.out.println("\n===== SCHOLARSHIP TRACKER =====");
            System.out.println("1. Add Scholarship");
            System.out.println("2. View Applications");
            System.out.println("3. Search Scholarship");
            System.out.println("4. Update Application Status");
            System.out.println("5. Application Summary");
            System.out.println("6. Exit");

            System.out.print("\nEnter Your Choice: ");

            if (!sc.hasNextInt()) {
                System.out.println("Please enter a valid number!");
                sc.nextLine();
                continue;
            }

            choice = sc.nextInt();

            switch (choice) {
                case 1:
                    addApplication();
                    break;

                case 2:
                    viewApplications();
                    break;

                case 3:
                    searchApplication();
                    break;

                case 4:
                    updateStatus();
                    break;

                case 5:
                    showSummary();
                    break;

                case 6:
                    System.out.println("Thank you for using the tracker!");
                    break;

                default:
                    System.out.println("Invalid choice!");
            }

        } while (choice != 6);

        sc.close();
    }
}
