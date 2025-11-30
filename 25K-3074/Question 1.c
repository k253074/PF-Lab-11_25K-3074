#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    int roll;
    float marks[3];
    float percentage;
    char grade[3];
};

void calculate(struct Student *s) {
    float total = s->marks[0] + s->marks[1] + s->marks[2];
    s->percentage = total / 3.0;

    if (s->percentage >= 90) strcpy(s->grade, "A+");
    else if (s->percentage >= 80) strcpy(s->grade, "A");
    else if (s->percentage >= 70) strcpy(s->grade, "B+");
    else if (s->percentage >= 60) strcpy(s->grade, "B");
    else if (s->percentage >= 50) strcpy(s->grade, "C");
    else strcpy(s->grade, "F");
}

void inputStudents(struct Student s[], int n) {
	int i,j;
    for (i = 0; i < n; i++) {
        printf("\nEnter details for Student %d\n", i + 1);

        printf("Enter name: ");
        scanf(" %[^\n]", s[i].name);

        printf("Enter roll number: ");
        scanf("%d", &s[i].roll);

        for (j = 0; j < 3; j++) {
            do {
                printf("Enter marks for subject %d (0-100): ", j + 1);
                scanf("%f", &s[i].marks[j]);
            } while (s[i].marks[j] < 0 || s[i].marks[j] > 100);
        }

        calculate(&s[i]);
    }
}

void display(struct Student s) {
    printf("\nName: %s", s.name);
    printf("\nRoll No: %d", s.roll);
    printf("\nPercentage: %.2f", s.percentage);
    printf("\nGrade: %s\n", s.grade);
}

void findByGrade(struct Student s[], int n, char grade[]) {
    printf("\nStudents with Grade %s:\n", grade);
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(s[i].grade, grade) == 0)
            display(s[i]);
}

void searchByRoll(struct Student s[], int n, int roll) {
	int i;
    for (i = 0; i < n; i++)
        if (s[i].roll == roll) {
            display(s[i]);
            return;
        }
    printf("\nStudent not found!\n");
}

void searchByName(struct Student s[], int n, char name[]) {
	int i;
    for (i = 0; i < n; i++)
        if (strcmp(s[i].name, name) == 0) {
            display(s[i]);
            return;
        }
    printf("\nStudent not found!\n");
}

float classAverage(struct Student s[], int n) {
    float total = 0;
    int i;
    for (i = 0; i < n; i++)
        total += s[i].percentage;
    return total / n;
}

void aboveBelowAverage(struct Student s[], int n, float avg) {
    printf("\nClass Average: %.2f\n", avg);

    printf("\nStudents ABOVE average:\n");
    int i;
    for (i = 0; i < n; i++)
        if (s[i].percentage > avg)
            display(s[i]);

    printf("\nStudents BELOW average:\n");
    for (i = 0; i < n; i++)
        if (s[i].percentage < avg)
            display(s[i]);
}

void rankStudents(struct Student s[], int n) {
    struct Student temp;
    int i,j;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (s[j].percentage > s[i].percentage) {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    printf("\n--- Rank List ---\n");
    for (i = 0; i < n; i++) {
        printf("\nRank %d:", i + 1);
        display(s[i]);
    }
}

int main() {
    int n, choice;

    printf("Enter number of students: ");
    scanf("%d", &n);

    struct Student s[n];  // <-- No #define MAX, uses VLA

    inputStudents(s, n);

    while (1) {
        printf("\n---- MENU ----\n");
        printf("1. Search by Roll Number\n");
        printf("2. Search by Name\n");
        printf("3. Find Students by Grade\n");
        printf("4. Show Class Average & Above/Below List\n");
        printf("5. Show Rank List\n");
        printf("6. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int roll;
            printf("Enter roll number: ");
            scanf("%d", &roll);
            searchByRoll(s, n, roll);
        }
        else if (choice == 2) {
            char name[50];
            printf("Enter name: ");
            scanf(" %[^\n]", name);
            searchByName(s, n, name);
        }
        else if (choice == 3) {
            char grade[3];
            printf("Enter grade (A+,A,B+,B,C,F): ");
            scanf("%s", grade);
            findByGrade(s, n, grade);
        }
        else if (choice == 4) {
            float avg = classAverage(s, n);
            aboveBelowAverage(s, n, avg);
        }
        else if (choice == 5) {
            rankStudents(s, n);
        }
        else if (choice == 6) {
            break;
        }
        else {
            printf("Invalid choice!");
        }
    }

    return 0;
}

