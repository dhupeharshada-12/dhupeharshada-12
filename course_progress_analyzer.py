# Smart Online Course Progress Analyzer

courses = []


def add_course():
    print("\n--- Add New Course ---")

    name = input("Enter course name: ").strip()
    platform = input("Enter learning platform: ").strip()

    try:
        total_lessons = int(input("Enter total lessons: "))

        if total_lessons <= 0:
            print("Total lessons must be greater than zero.")
            return

    except ValueError:
        print("Please enter a valid number.")
        return

    if not name or not platform:
        print("Course name and platform are required.")
        return

    course = {
        "name": name,
        "platform": platform,
        "total": total_lessons,
        "completed": 0
    }

    courses.append(course)

    print("Course added successfully!")


def view_courses():
    print("\n--- Enrolled Courses ---")

    if not courses:
        print("No courses available.")
        return

    for i, course in enumerate(courses, start=1):
        percentage = (
            course["completed"] / course["total"]
        ) * 100

        print(f"\nCourse {i}")
        print("Name:", course["name"])
        print("Platform:", course["platform"])
        print("Total Lessons:", course["total"])
        print("Completed Lessons:", course["completed"])
        print(f"Progress: {percentage:.2f}%")


def update_progress():
    name = input("\nEnter course name: ").strip().lower()

    for course in courses:
        if course["name"].lower() == name:

            try:
                completed = int(
                    input("Enter completed lessons: ")
                )

                if completed < 0 or completed > course["total"]:
                    print("Invalid lesson count!")
                    return

            except ValueError:
                print("Please enter a valid number.")
                return

            course["completed"] = completed

            print("Progress updated successfully!")
            return

    print("Course not found!")


def search_course():
    keyword = input("\nEnter course name to search: ").strip().lower()

    if not keyword:
        print("Search term cannot be empty.")
        return

    found = False

    for course in courses:
        if keyword in course["name"].lower():
            print("\nCourse Found!")
            print("Name:", course["name"])
            print("Platform:", course["platform"])
            print("Completed:", course["completed"])
            print("Total:", course["total"])
            found = True

    if not found:
        print("No matching course found.")


def show_statistics():
    print("\n--- Learning Statistics ---")

    if not courses:
        print("No course data available.")
        return

    total_lessons = sum(c["total"] for c in courses)
    completed_lessons = sum(c["completed"] for c in courses)
    pending_lessons = total_lessons - completed_lessons

    percentage = (completed_lessons / total_lessons) * 100

    print("Total Courses:", len(courses))
    print("Total Lessons:", total_lessons)
    print("Completed Lessons:", completed_lessons)
    print("Pending Lessons:", pending_lessons)
    print(f"Overall Progress: {percentage:.2f}%")


def main():
    while True:
        print("\n===== Course Progress Analyzer =====")
        print("1. Add Course")
        print("2. View Courses")
        print("3. Update Progress")
        print("4. Search Course")
        print("5. Learning Statistics")
        print("6. Exit")

        choice = input("\nEnter your choice: ").strip()

        if choice == "1":
            add_course()

        elif choice == "2":
            view_courses()

        elif choice == "3":
            update_progress()

        elif choice == "4":
            search_course()

        elif choice == "5":
            show_statistics()

        elif choice == "6":
            print("Thank you for using Course Progress Analyzer!")
            break

        else:
            print("Invalid choice! Please try again.")


if __name__ == "__main__":
    main()
