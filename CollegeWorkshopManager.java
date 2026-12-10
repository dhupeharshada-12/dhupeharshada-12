import java.util.ArrayList;
import java.util.Scanner;

class Workshop {
    int id;
    String name;
    String trainer;
    int capacity;

    ArrayList<String> participants = new ArrayList<>();
    ArrayList<String> attendance = new ArrayList<>();

    Workshop(int id, String name, String trainer, int capacity) {
        this.id = id;
        this.name = name;
        this.trainer = trainer;
        this.capacity = capacity;
    }

    void display() {
        System.out.println("\nWorkshop ID: " + id);
        System.out.println("Workshop Name: " + name);
        System.out.println("Trainer: " + trainer);
        System.out.println("Capacity: " + capacity);
        System.out.println("Registered Students: " + participants.size());
    }
}

public class CollegeWorkshopManager {

    static ArrayList<Workshop> workshops = new ArrayList<>();
    static Scanner sc = new Scanner(System.in);

    static void addWorkshop() {
        System.out.println("\n--- Add Workshop ---");

        System.out.print("Enter Workshop ID: ");
        if (!sc.hasNextInt()) {
            System.out.println("Invalid ID!");
            sc.nextLine();
            return;
        }

        int id = sc.nextInt();
        sc.nextLine();

        for (Workshop w : workshops) {
            if (w.id == id) {
                System.out.println("Workshop ID already exists!");
                return;
            }
        }

        System.out.print("Enter Workshop Name: ");
        String name = sc.nextLine().trim();

        System.out.print("Enter Trainer Name: ");
        String trainer = sc.nextLine().trim();

        System.out.print("Enter Maximum Capacity: ");

        if (!sc.hasNextInt()) {
            System.out.println("Invalid capacity!");
            sc.nextLine();
            return;
        }

        int capacity = sc.nextInt();
        sc.nextLine();

        if (name.isEmpty() || trainer.isEmpty() || capacity <= 0) {
            System.out.println("Please enter valid details!");
            return;
        }

        workshops.add(new Workshop(id, name, trainer, capacity));

        System.out.println("Workshop added successfully!");
    }

    static void viewWorkshops() {
        System.out.println("\n--- Available Workshops ---");

        if (workshops.isEmpty()) {
            System.out.println("No workshops available.");
            return;
        }

        for (Workshop w : workshops) {
            w.display();
        }
    }

    static void registerStudent() {
        System.out.print("\nEnter Workshop ID: ");

        if (!sc.hasNextInt()) {
            System.out.println("Invalid ID!");
            sc.nextLine();
            return;
        }

        int id = sc.nextInt();
        sc.nextLine();

        for (Workshop w : workshops) {
            if (w.id == id) {

                if (w.participants.size() >= w.capacity) {
                    System.out.println("Workshop is full!");
                    return;
                }

                System.out.print("Enter Student Name: ");
                String student = sc.nextLine().trim();

                if (student.isEmpty()) {
                    System.out.println("Student name cannot be empty!");
                    return;
                }

                if (w.participants.contains(student)) {
                    System.out.println("Student already registered!");
                    return;
                }

                w.participants.add(student);

                System.out.println("Registration successful!");
                return;
            }
        }

        System.out.println("Workshop not found!");
    }

    static void searchWorkshop() {
        System.out.print("\nEnter Workshop Name: ");
        String name = sc.nextLine().trim();

        boolean found = false;

        for (Workshop w : workshops) {
            if (w.name.toLowerCase().contains(name.toLowerCase())) {
                w.display();
                found = true;
            }
        }

        if (!found) {
            System.out.println("Workshop not found!");
        }
    }

    static void viewParticipants() {
        System.out.print("\nEnter Workshop ID: ");

        if (!sc.hasNextInt()) {
            System.out.println("Invalid ID!");
            sc.nextLine();
            return;
        }

        int id = sc.nextInt();
        sc.nextLine();

        for (Workshop w : workshops) {
            if (w.id == id) {

                System.out.println("\n--- Participants ---");

                if (w.participants.isEmpty()) {
                    System.out.println("No registrations yet.");
                    return;
                }

                for (String student : w.participants) {
                    String status = w.attendance.contains(student)
                            ? "Present" : "Not Marked";

                    System.out.println(student + " - " + status);
                }

                return;
            }
        }

        System.out.println("Workshop not found!");
    }

    static void markAttendance() {
        System.out.print("\nEnter Workshop ID: ");

        if (!sc.hasNextInt()) {
            System.out.println("Invalid ID!");
            sc.nextLine();
            return;
        }

        int id = sc.nextInt();
        sc.nextLine();

        for (Workshop w : workshops) {
            if (w.id == id) {

                System.out.print("Enter Student Name: ");
                String student = sc.nextLine().trim();

                if (w.participants.contains(student)) {
                    if (!w.attendance.contains(student)) {
                        w.attendance.add(student);
                        System.out.println("Attendance marked!");
                    } else {
                        System.out.println("Attendance already marked!");
                    }
                } else {
                    System.out.println("Student is not registered!");
                }

                return;
            }
        }

        System.out.println("Workshop not found!");
    }

    public static void main(String[] args) {

        while (true) {
            System.out.println("\n===== College Workshop Manager =====");
            System.out.println("1. Add Workshop");
            System.out.println("2. View Workshops");
            System.out.println("3. Register Student");
            System.out.println("4. Search Workshop");
            System.out.println("5. View Participants");
            System.out.println("6. Mark Attendance");
            System.out.println("7. Exit");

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
                    addWorkshop();
                    break;

                case 2:
                    viewWorkshops();
                    break;

                case 3:
                    registerStudent();
                    break;

                case 4:
                    searchWorkshop();
                    break;

                case 5:
                    viewParticipants();
                    break;

                case 6:
                    markAttendance();
                    break;

                case 7:
                    System.out.println("Thank you for using the system!");
                    sc.close();
                    return;

                default:
                    System.out.println("Invalid choice!");
            }
        }
    }
          }
