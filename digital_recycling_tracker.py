# Smart Campus Lost Item Finder

items = []

def report_item():
    print("\n--- Report Item ---")

    name = input("Enter item name: ").strip()
    location = input("Enter location: ").strip()
    status = input("Lost or Found: ").strip().title()

    if not name or not location:
        print("Item name and location are required.")
        return

    if status not in ["Lost", "Found"]:
        print("Status must be Lost or Found.")
        return

    item = {
        "name": name,
        "location": location,
        "status": status
    }

    items.append(item)
    print("Item reported successfully!")

def view_items():
    print("\n--- All Reported Items ---")

    if not items:
        print("No items reported yet.")
        return

    for i, item in enumerate(items, start=1):
        print(f"\nItem {i}")
        print("Name:", item["name"])
        print("Location:", item["location"])
        print("Status:", item["status"])

def search_item():
    keyword = input("\nEnter item name to search: ").strip().lower()

    if not keyword:
        print("Search term cannot be empty.")
        return

    found = False

    for item in items:
        if keyword in item["name"].lower():
            print("\nItem Found!")
            print("Name:", item["name"])
            print("Location:", item["location"])
            print("Status:", item["status"])
            found = True

    if not found:
        print("No matching item found.")

def main():
    while True:
        print("\n===== Campus Lost Item Finder =====")
        print("1. Report Item")
        print("2. View All Items")
        print("3. Search Item")
        print("4. Exit")

        choice = input("Enter choice: ").strip()

        if choice == "1":
            report_item()

        elif choice == "2":
            view_items()

        elif choice == "3":
            search_item()

        elif choice == "4":
            print("Exiting application...")
            break

        else:
            print("Invalid choice!")

main()
