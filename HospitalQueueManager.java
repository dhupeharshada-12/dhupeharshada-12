import java.util.ArrayList;
import java.util.Scanner;

class Appointment {
    int appointmentId;
    String patientName;
    String doctorName;
    String date;
    String status;

    Appointment(int id, String patient, String doctor, String date) {
        this.appointmentId = id;
        this.patientName = patient;
        this.doctorName = doctor;
        this.date = date;
        this.status = "Waiting";
    }

    void display() {
        System.out.println("\nAppointment ID: " + appointmentId);
        System.out.println("Patient: " + patientName);
        System.out.println("Doctor: " + doctorName);
        System.out.println("Date: " + date);
        System.out.println("Status: " + status);
    }
}

public class HospitalQueueManager {

    static ArrayList<Appointment> appointments = new ArrayList<>();
    static Scanner sc = new Scanner(System.in);

    static void addAppointment() {

        System.out.print("\nEnter Appointment ID: ");
        int id = sc.nextInt();
        sc.nextLine();

        for (Appointment a : appointments) {
            if (a.appointmentId == id) {
                System.out.println("Appointment ID already exists!");
                return;
            }
        }

        System.out.print("Enter Patient Name: ");
        String patient = sc.nextLine().trim();

        System.out.print("Enter Doctor Name: ");
        String doctor = sc.nextLine().trim();

        System.out.print("Enter Appointment Date (DD-MM-YYYY): ");
        String date = sc.nextLine().trim();

        if (patient.isEmpty() || doctor.isEmpty()
                || !date.matches("\\d{2}-\\d{2}-\\d{4}")) {
            System.out.println("Invalid appointment details!");
            return;
        }

        appointments.add(new Appointment(id, patient, doctor, date));

        System.out.println("\nAppointment registered successfully!");
    }

    static void viewAppointments() {

        if (appointments.isEmpty()) {
            System.out.println("\nNo appointments available.");
            return;
        }

        System.out.println("\n===== APPOINTMENT RECORDS =====");

        for (Appointment a : appointments) {
            a.display();
        }
    }

    static void searchAppointment() {

        System.out.print("\nEnter Appointment ID: ");
        int id = sc.nextInt();

        for (Appointment a : appointments) {
            if (a.appointmentId == id) {
                System.out.println("\nAppointment Found!");
                a.display();
                return;
            }
        }

        System.out.println("Appointment not found!");
    }

    static void updateStatus() {

        System.out.print("\nEnter Appointment ID: ");
        int id = sc.nextInt();

        for (Appointment a : appointments) {

            if (a.appointmentId == id) {

                System.out.println("\n1. Waiting");
                System.out.println("2. In Consultation");
                System.out.println("3. Completed");
                System.out.println("4. Cancelled");

                System.out.print("Select Status: ");
                int choice = sc.nextInt();

                switch (choice) {
                    case 1:
                        a.status = "Waiting";
                        break;

                    case 2:
                        a.status = "In Consultation";
                        break;

                    case 3:
                        a.status = "Completed";
                        break;

                    case 4:
                        a.status = "Cancelled";
                        break;

                    default:
                        System.out.println("Invalid choice!");
                        return;
                }

                System.out.println("Appointment status updated!");
                return;
            }
        }

        System.out.println("Appointment not found!");
    }

    static void countWaiting() {

        int waiting = 0;

        for (Appointment a : appointments) {
            if (a.status.equals("Waiting")) {
                waiting++;
            }
        }

        System.out.println("\nTotal Appointments: " + appointments.size());
        System.out.println("Waiting Patients: " + waiting);
    }

    public static void main(String[] args) {

        int choice = 0;

        do {
            System.out.println("\n===== HOSPITAL QUEUE MANAGER =====");
            System.out.println("1. Register Appointment");
            System.out.println("2. View Appointments");
            System.out.println("3. Search Appointment");
            System.out.println("4. Update Appointment Status");
            System.out.println("5. Count Waiting Patients");
            System.out.println("6. Exit");

            System.out.print("\nEnter Your Choice: ");

            if (!sc.hasNextInt()) {
                System.out.println("Please enter a valid number.");
                sc.nextLine();
                continue;
            }

            choice = sc.nextInt();

            switch (choice) {

                case 1:
                    addAppointment();
                    break;

                case 2:
                    viewAppointments();
                    break;

                case 3:
                    searchAppointment();
                    break;

                case 4:
                    updateStatus();
                    break;

                case 5:
                    countWaiting();
                    break;

                case 6:
                    System.out.println("Thank you for using the system!");
                    break;

                default:
                    System.out.println("Invalid choice!");
            }

        } while (choice != 6);

        sc.close();
    }
    }
