# Internship Skill Gap Analyzer

def get_skills():
    skills = input("Enter your skills separated by commas: ")

    return set(
        skill.strip().lower()
        for skill in skills.split(",")
        if skill.strip()
    )


def analyze_skills(student_skills, required_skills):

    matching = student_skills.intersection(required_skills)
    missing = required_skills.difference(student_skills)

    total = len(required_skills)

    if total == 0:
        percentage = 0
    else:
        percentage = (len(matching) / total) * 100

    return matching, missing, percentage


def display_report(matching, missing, percentage):

    print("\n====== SKILL GAP REPORT ======")

    print("\nMatching Skills:")

    if matching:
        for skill in sorted(matching):
            print("-", skill.title())
    else:
        print("No matching skills found.")

    print("\nSkills to Improve:")

    if missing:
        for skill in sorted(missing):
            print("-", skill.title())
    else:
        print("No missing skills!")

    print(f"\nSkill Match: {percentage:.2f}%")

    if percentage >= 80:
        print("Status: Strong Skill Match")
    elif percentage >= 50:
        print("Status: Moderate Skill Match")
    else:
        print("Status: More Preparation Recommended")


def save_report(matching, missing, percentage):

    with open("skill_gap_report.txt", "w") as file:

        file.write("INTERNSHIP SKILL GAP REPORT\n")
        file.write("===========================\n")

        file.write("\nMatching Skills:\n")

        for skill in sorted(matching):
            file.write(skill.title() + "\n")

        file.write("\nMissing Skills:\n")

        for skill in sorted(missing):
            file.write(skill.title() + "\n")

        file.write(
            f"\nSkill Match Percentage: {percentage:.2f}%\n"
        )

    print("\nReport saved as skill_gap_report.txt")


def main():

    print("================================")
    print("   INTERNSHIP SKILL ANALYZER")
    print("================================")

    print("\nEnter your current skills:")
    student_skills = get_skills()

    print("\nEnter internship required skills:")
    required_skills = get_skills()

    if not required_skills:
        print("Please enter at least one required skill.")
        return

    matching, missing, percentage = analyze_skills(
        student_skills,
        required_skills
    )

    display_report(matching, missing, percentage)

    save_report(matching, missing, percentage)


if __name__ == "__main__":
    main()
