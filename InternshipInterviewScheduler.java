import java.util.ArrayList;
import java.util.Scanner;

class Interview {
    int studentId;
    String studentName;
    String companyName;
    String interviewDate;
    String status;

    Interview(int id, String name, String company, String date) {
        studentId = id;
        studentName = name;
        companyName = company;
        interviewDate = date;
        status = "Scheduled";
    }

    void display() {
        System.out.println("\nStudent ID: " + studentId);
        System.out.println("Student Name: " + studentName);
        System.out.println("Company: " + companyName);
        System.out.println("Interview Date: " + interviewDate);
        System.out.println("Status: " + status);
    }
}

public class InternshipInterviewScheduler {

    static ArrayList<Interview> interviews = new ArrayList<>();
    static Scanner sc = new Scanner(System.in);

    static void registerStudent() {
        System.out.println("\n--- Student Registration ---");

        System.out.print("Enter Student ID: ");

        if (!sc.hasNextInt()) {
            System.out.println("Invalid ID!");
            sc.nextLine();
            return;
        }

        int id = sc.nextInt();
        sc.nextLine();

        for (Interview i : interviews) {
            if (i.studentId == id) {
                System.out.println("Student ID already exists!");
                return;
            }
        }

        System.out.print("Enter Student Name: ");
        String name = sc.nextLine().trim();

        System.out.print("Enter Company Name: ");
        String company = sc.nextLine().trim();

        System.out.print("Enter Interview Date: ");
        String date = sc.nextLine().trim();

        if (name.isEmpty() || company.isEmpty() || date.isEmpty()) {
            System.out.println("All fields are required!");
            return;
        }

        interviews.add(new Interview(id, name, company, date));

        System.out.println("Interview registered successfully!");
    }

    static void viewInterviews() {
        System.out.println("\n--- Interview Schedule ---");

        if (interviews.isEmpty()) {
            System.out.println("No interview records found.");
            return;
        }

        for (Interview i : interviews) {
            i.display();
        }
    }

    static void searchStudent() {
        System.out.print("\nEnter student name: ");
        String name = sc.nextLine().trim();

        boolean found = false;

        for (Interview i : interviews) {
            if (i.studentName.equalsIgnoreCase(name)) {
                i.display();
                found = true;
            }
        }

        if (!found) {
            System.out.println("Student not found!");
        }
    }

    static void updateStatus() {
        System.out.print("\nEnter Student ID: ");

        if (!sc.hasNextInt()) {
            System.out.println("Invalid ID!");
            sc.nextLine();
            return;
        }

        int id = sc.nextInt();
        sc.nextLine();

        for (Interview i : interviews) {
            if (i.studentId == id) {

                System.out.println("1. Selected");
                System.out.println("2. Rejected");
                System.out.println("3. Rescheduled");

                System.out.print("Choose status: ");

                String choice = sc.nextLine();

                switch (choice) {
                    case "1":
                        i.status = "Selected";
                        break;

                    case "2":
                        i.status = "Rejected";
                        break;

                    case "3":
                        i.status = "Rescheduled";
                        break;

                    default:
                        System.out.println("Invalid choice!");
                        return;
                }

                System.out.println("Status updated successfully!");
                return;
            }
        }

        System.out.println("Student ID not found!");
    }

    static void showStatistics() {
        int selected = 0;
        int rejected = 0;
        int scheduled = 0;
        int rescheduled = 0;

        for (Interview i : interviews) {
            switch (i.status) {
                case "Selected":
                    selected++;
                    break;

                case "Rejected":
                    rejected++;
                    break;

                case "Scheduled":
                    scheduled++;
                    break;

                case "Rescheduled":
                    rescheduled++;
                    break;
            }
        }

        System.out.println("\n--- Interview Statistics ---");
        System.out.println("Total Registrations: " + interviews.size());
        System.out.println("Selected: " + selected);
        System.out.println("Rejected: " + rejected);
        System.out.println("Scheduled: " + scheduled);
        System.out.println("Rescheduled: " + rescheduled);
    }

    public static void main(String[] args) {

        while (true) {
            System.out.println("\n===== Internship Interview Scheduler =====");
            System.out.println("1. Register Student");
            System.out.println("2. View Interviews");
            System.out.println("3. Search Student");
            System.out.println("4. Update Interview Status");
            System.out.println("5. View Statistics");
            System.out.println("6. Exit");

            System.out.print("\nEnter your choice: ");

            if (!sc.hasNextInt()) {
                System.out.println("Please enter a valid number!");
                sc.nextLine();
                continue;
            }

            int choice = sc.nextInt();
            sc.nextLine();

            switch (choice) {
                case 1:
                    registerStudent();
                    break;

                case 2:
                    viewInterviews();
                    break;

                case 3:
                    searchStudent();
                    break;

                case 4:
                    updateStatus();
                    break;

                case 5:
                    showStatistics();
                    break;

                case 6:
                    System.out.println("Thank you for using the system!");
                    sc.close();
                    return;

                default:
                    System.out.println("Invalid choice!");
            }
        }
    }
}
