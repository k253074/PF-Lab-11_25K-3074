#include <stdio.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    char department[20];
    char designation[20];
    float salary;
    int joinDay, joinMonth, joinYear;
    char phone[20];
    char email[50];

    int yearsExperience;     
    int yearsInRole;         
};

void calculateExperience(struct Employee *e, int currentYear) {
    e->yearsExperience = currentYear - e->joinYear;
}

void addEmployee(struct Employee emp[], int n, int currentYear) {
	int i;
    for (i = 0; i < n; i++) {
        printf("\nEnter details for Employee %d\n", i + 1);

        printf("Employee ID: ");
        scanf("%d", &emp[i].id);

        printf("Name: ");
        scanf(" %[^\n]", emp[i].name);

        printf("Department (IT/HR/Finance/Marketing/Operations): ");
        scanf("%s", emp[i].department);

        printf("Designation (Intern/Junior/Senior/Manager/Director): ");
        scanf("%s", emp[i].designation);

        printf("Salary: ");
        scanf("%f", &emp[i].salary);

        printf("Date of joining (DD MM YYYY): ");
        scanf("%d %d %d", &emp[i].joinDay, &emp[i].joinMonth, &emp[i].joinYear);

        printf("Phone number: ");
        scanf("%s", emp[i].phone);

        printf("Email: ");
        scanf("%s", emp[i].email);

        printf("Years in current role: ");
        scanf("%d", &emp[i].yearsInRole);

        calculateExperience(&emp[i], currentYear);
    }
}

void displayEmployee(struct Employee e) {
    printf("\n--- Employee Details ---\n");
    printf("ID: %d\n", e.id);
    printf("Name: %s\n", e.name);
    printf("Department: %s\n", e.department);
    printf("Designation: %s\n", e.designation);
    printf("Salary: %.2f\n", e.salary);
    printf("Date of Joining: %02d-%02d-%04d\n", e.joinDay, e.joinMonth, e.joinYear);
    printf("Phone: %s\n", e.phone);
    printf("Email: %s\n", e.email);
    printf("Experience: %d years\n", e.yearsExperience);
    printf("Years in current role: %d\n", e.yearsInRole);
}

void departmentSalaryStats(struct Employee emp[], int n) {
    char dept[20];
    printf("\nEnter Department: ");
    scanf("%s", dept);

    float total = 0, min = 1e9, max = 0;
    int count = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (strcmp(emp[i].department, dept) == 0) {
            total += emp[i].salary;
            if (emp[i].salary < min) min = emp[i].salary;
            if (emp[i].salary > max) max = emp[i].salary;
            count++;
        }
    }

    if (count == 0) {
        printf("\nNo employees found in this department.\n");
        return;
    }

    printf("\n--- Salary Stats for Department: %s ---\n", dept);
    printf("Average Salary: %.2f\n", total / count);
    printf("Minimum Salary: %.2f\n", min);
    printf("Maximum Salary: %.2f\n", max);
}

void appraisal(struct Employee emp[], int n) {
    int id,i;
    float percent;

    printf("\nEnter Employee ID for appraisal: ");
    scanf("%d", &id);

    printf("Enter increment percentage (5–15): ");
    scanf("%f", &percent);

    if (percent < 5 || percent > 15) {
        printf("Invalid percentage!\n");
        return;
    }

    for (i = 0; i < n; i++) {
        if (emp[i].id == id) {
            emp[i].salary += emp[i].salary * (percent / 100);
            printf("New Salary: %.2f\n", emp[i].salary);
            return;
        }
    }
    printf("Employee not found!\n");
}

void searchByDepartment(struct Employee emp[], int n) {
	int i;
    char dept[20];
    printf("Enter department: ");
    scanf("%s", dept);

    for (i = 0; i < n; i++)
        if (strcmp(emp[i].department, dept) == 0)
            displayEmployee(emp[i]);
}

/// Search by designation
void searchByDesignation(struct Employee emp[], int n) {
	int i;
    char des[20];
    printf("Enter designation: ");
    scanf("%s", des);

    for (i = 0; i < n; i++)
        if (strcmp(emp[i].designation, des) == 0)
            displayEmployee(emp[i]);
}

void searchByExperience(struct Employee emp[], int n) {
    int exp,i;
    printf("Enter minimum experience (years): ");
    scanf("%d", &exp);

    for (i = 0; i < n; i++)
        if (emp[i].yearsExperience >= exp)
            displayEmployee(emp[i]);
}


void promotionEligible(struct Employee emp[], int n) {
	int i;
    printf("\n--- Employees Eligible for Promotion (>3 years in role) ---\n");
    for (i = 0; i < n; i++)
        if (emp[i].yearsInRole > 3)
            displayEmployee(emp[i]);
}

int main() {
    int n, choice, currentYear;

    printf("Enter number of employees: ");
    scanf("%d", &n);

    printf("Enter current year: ");
    scanf("%d", &currentYear);

    struct Employee emp[n];

    addEmployee(emp, n, currentYear);

    while (1) {
        printf("\n-------- MENU --------\n");
        printf("1. Search by Department\n");
        printf("2. Search by Designation\n");
        printf("3. Search by Experience\n");
        printf("4. Department Salary Statistics\n");
        printf("5. Annual Appraisal\n");
        printf("6. Promotion Eligibility\n");
        printf("7. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: searchByDepartment(emp, n); break;
            case 2: searchByDesignation(emp, n); break;
            case 3: searchByExperience(emp, n); break;
            case 4: departmentSalaryStats(emp, n); break;
            case 5: appraisal(emp, n); break;
            case 6: promotionEligible(emp, n); break;
            case 7: return 0;
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}

