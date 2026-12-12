from datetime import datetime

records = []

def add_record():
    print("\n--- Add Electricity Record ---")

    date = input("Enter date (DD-MM-YYYY): ")

    try:
        datetime.strptime(date, "%d-%m-%Y")
        units = float(input("Enter electricity units (kWh): "))
        rate = float(input("Enter cost per unit: "))

        if units < 0 or rate < 0:
            print("Units and rate cannot be negative.")
            return

        cost = units * rate

        record = {
            "date": date,
            "units": units,
            "rate": rate,
            "cost": cost
        }

        records.append(record)

        print("\nRecord added successfully!")
        print(f"Electricity Cost: Rs. {cost:.2f}")

    except ValueError:
        print("Invalid input! Please enter valid details.")


def view_records():
    print("\n--- Electricity Records ---")

    if not records:
        print("No records available.")
        return

    for index, record in enumerate(records, start=1):
        print(f"\nRecord {index}")
        print("Date:", record["date"])
        print("Units:", record["units"], "kWh")
        print("Rate: Rs.", record["rate"])
        print("Cost: Rs.", round(record["cost"], 2))


def calculate_total():
    if not records:
        print("No records available.")
        return

    total_units = sum(r["units"] for r in records)
    total_cost = sum(r["cost"] for r in records)

    print("\n--- Electricity Summary ---")
    print(f"Total Units: {total_units:.2f} kWh")
    print(f"Total Cost: Rs. {total_cost:.2f}")
    print(f"Average Cost: Rs. {total_cost / len(records):.2f}")


def highest_consumption():
    if not records:
        print("No records available.")
        return

    highest = max(records, key=lambda r: r["units"])

    print("\n--- Highest Consumption Day ---")
    print("Date:", highest["date"])
    print("Units:", highest["units"], "kWh")
    print("Cost: Rs.", round(highest["cost"], 2))


def search_record():
    date = input("Enter date to search (DD-MM-YYYY): ")

    found = False

    for record in records:
        if record["date"] == date:
            print("\nRecord Found!")
            print("Units:", record["units"], "kWh")
            print("Cost: Rs.", round(record["cost"], 2))
            found = True

    if not found:
        print("No record found for this date.")


def main():
    while True:
        print("\n====== ELECTRICITY USAGE ANALYZER ======")
        print("1. Add Electricity Record")
        print("2. View All Records")
        print("3. Calculate Total Usage and Cost")
        print("4. Highest Consumption Day")
        print("5. Search Record by Date")
        print("6. Exit")

        choice = input("\nEnter your choice: ")

        if choice == "1":
            add_record()

        elif choice == "2":
            view_records()

        elif choice == "3":
            calculate_total()

        elif choice == "4":
            highest_consumption()

        elif choice == "5":
            search_record()

        elif choice == "6":
            print("Thank you for using the analyzer!")
            break

        else:
            print("Invalid choice! Try again.")


if __name__ == "__main__":
    main()
