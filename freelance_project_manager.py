# Smart Freelance Project & Client Manager

projects = []

def add_project():
    print("\n--- Add New Project ---")

    client = input("Enter client name: ").strip()
    project = input("Enter project name: ").strip()
    deadline = input("Enter deadline: ").strip()

    if not client or not project or not deadline:
        print("All fields are required!")
        return

    try:
        amount = float(input("Enter project amount: ₹"))

        if amount <= 0:
            print("Amount must be greater than zero.")
            return

    except ValueError:
        print("Please enter a valid amount.")
        return

    record = {
        "client": client,
        "project": project,
        "deadline": deadline,
        "amount": amount,
        "payment": "Pending"
    }

    projects.append(record)

    print("\nProject added successfully!")


def view_projects():
    print("\n--- All Projects ---")

    if not projects:
        print("No projects available.")
        return

    for i, p in enumerate(projects, start=1):
        print(f"\nProject {i}")
        print("Client:", p["client"])
        print("Project:", p["project"])
        print("Deadline:", p["deadline"])
        print("Amount: ₹", p["amount"])
        print("Payment:", p["payment"])


def search_project():
    name = input("\nEnter client name: ").strip().lower()

    if not name:
        print("Client name cannot be empty.")
        return

    found = False

    for p in projects:
        if name in p["client"].lower():
            print("\nProject Found!")
            print("Client:", p["client"])
            print("Project:", p["project"])
            print("Amount: ₹", p["amount"])
            print("Payment:", p["payment"])
            found = True

    if not found:
        print("No matching project found.")


def update_payment():
    name = input("\nEnter project name: ").strip().lower()

    for p in projects:
        if p["project"].lower() == name:

            print("1. Paid")
            print("2. Pending")

            choice = input("Select payment status: ")

            if choice == "1":
                p["payment"] = "Paid"
                print("Payment updated successfully!")

            elif choice == "2":
                p["payment"] = "Pending"
                print("Payment status updated!")

            else:
                print("Invalid choice!")

            return

    print("Project not found.")


def show_earnings():
    total = sum(p["amount"] for p in projects)

    received = sum(
        p["amount"] for p in projects
        if p["payment"] == "Paid"
    )

    pending = total - received

    print("\n--- Earnings Report ---")
    print(f"Total Project Value: ₹{total:.2f}")
    print(f"Received Payments: ₹{received:.2f}")
    print(f"Pending Payments: ₹{pending:.2f}")


def main():
    while True:
        print("\n===== Freelance Project Manager =====")
        print("1. Add Project")
        print("2. View Projects")
        print("3. Search Project")
        print("4. Update Payment")
        print("5. Earnings Report")
        print("6. Exit")

        choice = input("\nEnter your choice: ")

        if choice == "1":
            add_project()

        elif choice == "2":
            view_projects()

        elif choice == "3":
            search_project()

        elif choice == "4":
            update_payment()

        elif choice == "5":
            show_earnings()

        elif choice == "6":
            print("Thank you for using the application!")
            break

        else:
            print("Invalid choice! Try again.")


if __name__ == "__main__":
    main()
