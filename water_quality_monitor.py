import json
import os
from datetime import datetime

FILE_NAME = "water_quality_records.json"

# Water quality records
records = []


def load_records():
    global records

    if os.path.exists(FILE_NAME):
        try:
            with open(FILE_NAME, "r") as file:
                records = json.load(file)
        except (json.JSONDecodeError, OSError):
            records = []


def save_records():
    with open(FILE_NAME, "w") as file:
        json.dump(records, file, indent=4)


def get_positive_number(message):
    while True:
        try:
            value = float(input(message))

            if value > 0:
                return value

            print("Please enter a positive value.")

        except ValueError:
            print("Invalid input. Enter a number.")


def check_quality(ph, turbidity, tds):
    issues = []

    if not 6.5 <= ph <= 8.5:
        issues.append("pH outside the selected reference range")

    if turbidity > 5:
        issues.append("High turbidity")

    if tds > 500:
        issues.append("High TDS")

    if issues:
        return "Review Required", issues

    return "Within Selected Limits", []


def add_record():
    print("\n--- Add Water Quality Record ---")

    location = input("Enter Location: ").strip()

    if not location:
        print("Location cannot be empty.")
        return

    ph = get_positive_number("Enter pH value: ")
    turbidity = get_positive_number("Enter Turbidity (NTU): ")
    tds = get_positive_number("Enter TDS (mg/L): ")

    status, issues = check_quality(ph, turbidity, tds)

    record = {
        "id": len(records) + 1,
        "location": location,
        "date": datetime.now().strftime("%d-%m-%Y %H:%M"),
        "ph": ph,
        "turbidity": turbidity,
        "tds": tds,
        "status": status,
        "issues": issues
    }

    records.append(record)
    save_records()

    print("\nRecord saved successfully!")
    print("Monitoring Status:", status)

    if issues:
        for issue in issues:
            print("-", issue)


def view_records():
    print("\n--- All Water Quality Records ---")

    if not records:
        print("No records available.")
        return

    for record in records:
        print("\nRecord ID:", record["id"])
        print("Location:", record["location"])
        print("Date:", record["date"])
        print("pH:", record["ph"])
        print("Turbidity:", record["turbidity"], "NTU")
        print("TDS:", record["tds"], "mg/L")
        print("Status:", record["status"])


def search_location():
    location = input("\nEnter location to search: ").strip().lower()

    found = False

    for record in records:
        if location in record["location"].lower():
            print("\nRecord ID:", record["id"])
            print("Location:", record["location"])
            print("pH:", record["ph"])
            print("Turbidity:", record["turbidity"])
            print("TDS:", record["tds"])
            print("Status:", record["status"])

            found = True

    if not found:
        print("No matching location found.")


def generate_report():
    print("\n--- Water Quality Report ---")

    if not records:
        print("No data available.")
        return

    total = len(records)
    review_required = sum(
        1 for r in records
        if r["status"] == "Review Required"
    )

    average_ph = sum(r["ph"] for r in records) / total
    average_tds = sum(r["tds"] for r in records) / total
    average_turbidity = sum(
        r["turbidity"] for r in records
    ) / total

    print("Total Records:", total)
    print("Records Requiring Review:", review_required)
    print("Average pH:", round(average_ph, 2))
    print("Average TDS:", round(average_tds, 2))
    print("Average Turbidity:", round(average_turbidity, 2))


def main():
    load_records()

    while True:
        print("\n===== WATER QUALITY MONITORING SYSTEM =====")
        print("1. Add Water Quality Record")
        print("2. View All Records")
        print("3. Search by Location")
        print("4. Generate Report")
        print("5. Exit")

        choice = input("Enter your choice: ").strip()

        if choice == "1":
            add_record()

        elif choice == "2":
            view_records()

        elif choice == "3":
            search_location()

        elif choice == "4":
            generate_report()

        elif choice == "5":
            print("Thank you for using the system!")
            break

        else:
            print("Invalid choice. Please try again.")


if __name__ == "__main__":
    main()
