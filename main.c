#include <stdio.h>

#define MAX_STUDENTS 50

// Student structure
struct Student {
    char name[50];
    int id;
    float math;
    float physics;
    float programming;
    float average;
    char grade;
};

struct Student students[MAX_STUDENTS];
int studentCount = 0;
void saveStudents() {
    FILE *file = fopen("students.dat", "wb");

    if (file == NULL) {
        printf("Error saving student records!\n");
        return;
    }

    fwrite(&studentCount, sizeof(int), 1, file);

    fwrite(students, sizeof(struct Student),
           studentCount, file);

    fclose(file);

    printf("Student records saved successfully!\n");
}
void loadStudents() {
    FILE *file = fopen("students.dat", "rb");

    if (file == NULL) {
        return;
    }

    if (fread(&studentCount, sizeof(int), 1, file) != 1 ||
        studentCount < 0 || studentCount > MAX_STUDENTS) {
        studentCount = 0;
        fclose(file);
        return;
    }

    if (fread(students, sizeof(struct Student),
              studentCount, file) != (size_t)studentCount) {
        studentCount = 0;
    }

    fclose(file);
}

// Calculate grade
char calculateGrade(float average) {
    if (average >= 80)
        return 'A';
    else if (average >= 70)
        return 'B';
    else if (average >= 60)
        return 'C';
    else if (average >= 50)
        return 'D';
    else
        return 'F';
}

// Register student
void registerStudent() {

    if (studentCount >= MAX_STUDENTS) {
        printf("Student storage is full!\n");
        return;
    }

    struct Student *s = &students[studentCount];

    printf("\nEnter student name: ");
    scanf(" %49[^\n]", s->name);

    printf("Enter student ID: ");
    scanf("%d", &s->id);

    // Check for duplicate student ID
for (int i = 0; i < studentCount; i++) {

    if (students[i].id == s->id) {
        printf("This student ID already exists!\n");
        return;
    }
}

    printf("Mathematics: ");
    scanf("%f", &s->math);

    printf("Physics: ");
    scanf("%f", &s->physics);

    printf("Programming: ");
    scanf("%f", &s->programming);

    if (s->math < 0 || s->math > 100 ||
        s->physics < 0 || s->physics > 100 ||
        s->programming < 0 || s->programming > 100) {

        printf("Invalid marks! All marks must be between 0 and 100.\n");
        return;
    }

    s->average = (s->math + s->physics + s->programming) / 3;
    s->grade = calculateGrade(s->average);

    studentCount++;
    saveStudents();

    printf("\nStudent registered successfully!\n");
}

// View all students
void viewStudents() {

    if (studentCount == 0) {
        printf("\nNo student records available.\n");
        return;
    }

    printf("\n===== REGISTERED STUDENTS =====\n");

    for (int i = 0; i < studentCount; i++) {

        printf("\nName: %s\n", students[i].name);
        printf("ID: %d\n", students[i].id);
        printf("Average: %.2f\n", students[i].average);
        printf("Grade: %c\n", students[i].grade);
    }
}

// Search student
void searchStudent() {

    int searchID;
    int found = 0;

    printf("\nEnter student ID: ");
    scanf("%d", &searchID);

    for (int i = 0; i < studentCount; i++) {

        if (students[i].id == searchID) {

            printf("\n===== STUDENT FOUND =====\n");
            printf("Name: %s\n", students[i].name);
            printf("ID: %d\n", students[i].id);
            printf("Average: %.2f\n", students[i].average);
            printf("Grade: %c\n", students[i].grade);

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nStudent not found!\n");
    }
}

void editStudent() {
    int searchID;
    int found = 0;

    printf("\nEnter student ID to edit: ");
    scanf("%d", &searchID);

    for (int i = 0; i < studentCount; i++) {

        if (students[i].id == searchID) {

            printf("\nStudent found: %s\n", students[i].name);

            printf("Enter new name: ");
            scanf(" %49[^\n]", students[i].name);

            printf("Enter new Mathematics mark: ");
            scanf("%f", &students[i].math);

            printf("Enter new Physics mark: ");
            scanf("%f", &students[i].physics);

            printf("Enter new Programming mark: ");
            scanf("%f", &students[i].programming);

            if (students[i].math < 0 || students[i].math > 100 ||
                students[i].physics < 0 || students[i].physics > 100 ||
                students[i].programming < 0 || students[i].programming > 100) {

                printf("Invalid marks! Edit cancelled.\n");
                return;
            }

            students[i].average =
                (students[i].math + students[i].physics +
                 students[i].programming) / 3;

            students[i].grade = calculateGrade(students[i].average);

            saveStudents();

            printf("Student record updated successfully!\n");

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student not found!\n");
    }
}

void deleteStudent() {
    int searchID;
    int found = 0;

    printf("\nEnter student ID to delete: ");
    scanf("%d", &searchID);

    for (int i = 0; i < studentCount; i++) {

        if (students[i].id == searchID) {

            printf("Deleting record for: %s\n", students[i].name);

            char confirm;

printf("Are you sure you want to delete this record? (Y/N): ");
scanf(" %c", &confirm);

if (confirm != 'Y' && confirm != 'y') {
    printf("Deletion cancelled.\n");
    return;
}

            // Shift remaining records to fill the gap
            for (int j = i; j < studentCount - 1; j++) {
                students[j] = students[j + 1];
            }

            studentCount--;

            saveStudents();

            printf("Student deleted successfully!\n");

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student not found!\n");
    }
}


// Main program
int main() {
    loadStudents();

    int choice;

    do {
        printf("\n==============================\n");
        printf("   STUDENT MANAGEMENT SYSTEM\n");
        printf("==============================\n");

        printf("1. Register Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student\n");
        printf("4. Edit Student Record\n");
        printf("5. Delete Student Record\n");
        printf("6. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                registerStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                searchStudent();
                break;
       
            case 4:
                editStudent();
                break;  

            case 5:
                deleteStudent();
                break;

            case 6:
                printf("\nThank you for using the system!\n");
                break;
           

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}