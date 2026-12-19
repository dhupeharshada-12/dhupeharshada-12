import json
import os

FILE_NAME = "documents.json"


def load_documents():
    if os.path.exists(FILE_NAME):
        try:
            with open(FILE_NAME, "r") as file:
                return json.load(file)
        except (json.JSONDecodeError, OSError):
            print("Could not read saved records.")
    return []


def save_documents(documents):
    with open(FILE_NAME, "w") as file:
        json.dump(documents, file, indent=4)


def add_document(documents):
    print("\n--- Add New Document ---")

    doc_id = input("Enter Document ID: ").strip()

    if any(d["id"] == doc_id for d in documents):
        print("Document ID already exists!")
        return

    name = input("Enter Document Name: ").strip()
    category = input("Enter Category: ").strip()
    file_path = input("Enter File Path: ").strip()
    description = input("Enter Description: ").strip()

    if not all([doc_id, name, category, file_path]):
        print("Required fields cannot be empty!")
        return

    document = {
        "id": doc_id,
        "name": name,
        "category": category,
        "file_path": file_path,
        "description": description
    }

    documents.append(document)
    save_documents(documents)

    print("Document added successfully!")


def view_documents(documents):
    print("\n--- All Documents ---")

    if not documents:
        print("No documents found.")
        return

    for doc in documents:
        print("\nDocument ID:", doc["id"])
        print("Name:", doc["name"])
        print("Category:", doc["category"])
        print("File Path:", doc["file_path"])
        print("Description:", doc["description"])
        print("--------------------------")


def search_document(documents):
    keyword = input("Enter document name or ID: ").strip().lower()

    found = False

    for doc in documents:
        if (keyword in doc["name"].lower()
                or keyword == doc["id"].lower()):

            print("\nDocument Found!")
            print("ID:", doc["id"])
            print("Name:", doc["name"])
            print("Category:", doc["category"])
            print("File Path:", doc["file_path"])

            found = True

    if not found:
        print("No matching document found.")


def update_document(documents):
    doc_id = input("Enter Document ID to update: ").strip()

    for doc in documents:
        if doc["id"] == doc_id:

            print("\n1. Update Name")
            print("2. Update Category")
            print("3. Update File Path")
            print("4. Update Description")

            choice = input("Enter your choice: ")

            fields = {
                "1": "name",
                "2": "category",
                "3": "file_path",
                "4": "description"
            }

            if choice not in fields:
                print("Invalid choice!")
                return

            new_value = input("Enter new value: ").strip()

            if not new_value:
                print("Value cannot be empty!")
                return

            doc[fields[choice]] = new_value

            save_documents(documents)
            print("Document updated successfully!")
            return

    print("Document not found!")


def category_report(documents):
    print("\n--- Category Summary ---")

    if not documents:
        print("No documents available.")
        return

    categories = {}

    for doc in documents:
        category = doc["category"]

        categories[category] = categories.get(category, 0) + 1

    for category, total in categories.items():
        print(f"{category}: {total} document(s)")


def delete_document(documents):
    doc_id = input("Enter Document ID to delete: ").strip()

    for doc in documents:
        if doc["id"] == doc_id:
            documents.remove(doc)
            save_documents(documents)

            print("Document deleted successfully!")
            return

    print("Document not found!")


def main():
    documents = load_documents()

    while True:
        print("\n====== PERSONAL DOCUMENT ORGANIZER ======")
        print("1. Add Document")
        print("2. View All Documents")
        print("3. Search Document")
        print("4. Update Document")
        print("5. Category Report")
        print("6. Delete Document")
        print("7. Exit")

        choice = input("\nEnter your choice: ")

        if choice == "1":
            add_document(documents)

        elif choice == "2":
            view_documents(documents)

        elif choice == "3":
            search_document(documents)

        elif choice == "4":
            update_document(documents)

        elif choice == "5":
            category_report(documents)

        elif choice == "6":
            delete_document(documents)

        elif choice == "7":
            print("Thank you for using Document Organizer!")
            break

        else:
            print("Invalid choice! Please try again.")


if __name__ == "__main__":
    main()
