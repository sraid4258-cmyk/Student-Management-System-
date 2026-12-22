
#include <stdio.h>

#define MAX_STUDENTS 100

struct Student {
    int id;
    char name[50];
    float math;
    float english;
    float programming;
    float average;
};

int findStudent(struct Student students[], int count, int id) {
    int i;

    for (i = 0; i < count; i++) {
        if (students[i].id == id) {
            return i;
        }
    }

    return -1;
}

float readMark(char subject[]) {
    float mark;
    int result;

    do {
        printf("Enter %s mark (0-100): ", subject);
        result = scanf("%f", &mark);

        if (result != 1) {
            printf("Invalid input. Enter a number.\n");

            while (getchar() != '\n');
            mark = -1;
        }
        else if (mark < 0 || mark > 100) {
            printf("Marks must be between 0 and 100.\n");
        }

    } while (mark < 0 || mark > 100);

    return mark;
}

void saveStudents(struct Student students[], int count) {
    FILE *file;
    int i;

    file = fopen("students.txt", "w");

    if (file == NULL) {
        printf("Error saving file.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(file, "%d|%s|%.2f|%.2f|%.2f\n",
                students[i].id,
                students[i].name,
                students[i].math,
                students[i].english,
                students[i].programming);
    }

    fclose(file);
    printf("Data saved successfully.\n");
}

int loadStudents(struct Student students[]) {
    FILE *file;
    int count = 0;

    file = fopen("students.txt", "r");

    if (file == NULL) {
        return 0;
    }

    while (count < MAX_STUDENTS &&
           fscanf(file, "%d|%49[^|]|%f|%f|%f",
                  &students[count].id,
                  students[count].name,
                  &students[count].math,
                  &students[count].english,
                  &students[count].programming) == 5) {

        students[count].average =
            (students[count].math +
             students[count].english +
             students[count].programming) / 3.0;

        count++;
    }

    fclose(file);
    return count;
}

int main() {
    struct Student students[MAX_STUDENTS];
    struct Student temp;

    int count = 0;
    int choice;
    int id;
    int index;
    int i;
    int j;

    count = loadStudents(students);

    printf("Student Management System\n");
    printf("Loaded %d student(s).\n", count);

    do {
        printf("\n===== MAIN MENU =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Calculate Results\n");
        printf("7. Sort Students\n");
        printf("8. Save Data\n");
        printf("9. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {

            case 1:
                if (count >= MAX_STUDENTS) {
                    printf("Student list is full.\n");
                    break;
                }

                printf("Enter Student ID: ");
                scanf("%d", &id);

                if (findStudent(students, count, id) != -1) {
                    printf("This ID already exists.\n");
                    break;
                }

                students[count].id = id;

                printf("Enter Student Name: ");
                scanf(" %49[^\n]", students[count].name);

                students[count].math = readMark("Math");
                students[count].english = readMark("English");
                students[count].programming = readMark("Programming");

                students[count].average =
                    (students[count].math +
                     students[count].english +
                     students[count].programming) / 3.0;

                count++;

                printf("Student added successfully.\n");
                break;

            case 2:
                if (count == 0) {
                    printf("No students available.\n");
                    break;
                }

                printf("\n===== STUDENT LIST =====\n");

                for (i = 0; i < count; i++) {
                    printf("\nID: %d\n", students[i].id);
                    printf("Name: %s\n", students[i].name);
                    printf("Math: %.2f\n", students[i].math);
                    printf("English: %.2f\n", students[i].english);
                    printf("Programming: %.2f\n", students[i].programming);
                    printf("Average: %.2f\n", students[i].average);
                }
                break;

            case 3:
                printf("Enter Student ID to search: ");
                scanf("%d", &id);

                index = findStudent(students, count, id);

                if (index == -1) {
                    printf("Student not found.\n");
                }
                else {
                    printf("\nStudent Found:\n");
                    printf("ID: %d\n", students[index].id);
                    printf("Name: %s\n", students[index].name);
                    printf("Average: %.2f\n", students[index].average);
                }
                break;

            case 4:
                printf("Enter Student ID to update: ");
                scanf("%d", &id);

                index = findStudent(students, count, id);

                if (index == -1) {
                    printf("Student not found.\n");
                }
                else {
                    printf("Enter New Name: ");
                    scanf(" %49[^\n]", students[index].name);

                    students[index].math = readMark("Math");
                    students[index].english = readMark("English");
                    students[index].programming = readMark("Programming");

                    students[index].average =
                        (students[index].math +
                         students[index].english +
                         students[index].programming) / 3.0;

                    printf("Student updated successfully.\n");
                }
                break;

            case 5:
                printf("Enter Student ID to delete: ");
                scanf("%d", &id);

                index = findStudent(students, count, id);

                if (index == -1) {
                    printf("Student not found.\n");
                }
                else {
                    for (i = index; i < count - 1; i++) {
                        students[i] = students[i + 1];
                    }

                    count--;
                    printf("Student deleted successfully.\n");
                }
                break;

            case 6:
                if (count == 0) {
                    printf("No students available.\n");
                    break;
                }

                for (i = 0; i < count; i++) {
                    students[i].average =
                        (students[i].math +
                         students[i].english +
                         students[i].programming) / 3.0;

                    printf("\nName: %s\n", students[i].name);
                    printf("Average: %.2f\n", students[i].average);

                    if (students[i].average >= 50) {
                        printf("Result: PASS\n");
                    }
                    else {
                        printf("Result: FAIL\n");
                    }
                }
                break;

            case 7:
                for (i = 0; i < count - 1; i++) {
                    for (j = 0; j < count - i - 1; j++) {
                        if (students[j].average < students[j + 1].average) {
                            temp = students[j];
                            students[j] = students[j + 1];
                            students[j + 1] = temp;
                        }
                    }
                }

                printf("Students sorted by average.\n");
                break;

            case 8:
                saveStudents(students, count);
                break;

            case 9:
                saveStudents(students, count);
                printf("Thank you for using the system.\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 9);

    return 0;
}
