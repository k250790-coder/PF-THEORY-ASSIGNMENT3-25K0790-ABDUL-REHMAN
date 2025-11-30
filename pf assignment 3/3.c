#include <stdio.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    char designation[50];
    float salary;
};

void inputEmployees(struct Employee e[], int n) {
    int i;
    for(i = 0; i < n; i++) {
        printf("Enter ID: ");
        scanf("%d", &e[i].id);
        printf("Enter Name: ");
        scanf("%s", e[i].name);
        printf("Enter Designation: ");
        scanf("%s", e[i].designation);
        printf("Enter Salary: ");
        scanf("%f", &e[i].salary);
    }
}

void displayEmployees(struct Employee e[], int n) {
    int i;
    printf("\nID\tName\tDesignation\tSalary\n");
    for(i = 0; i < n; i++) {
        printf("%d\t%s\t%s\t\t%.2f\n", e[i].id, e[i].name, e[i].designation, e[i].salary);
    }
}

void findHighestSalary(struct Employee e[], int n) {
    int i, index = 0;
    float max = e[0].salary;
    for(i = 1; i < n; i++) {
        if(e[i].salary > max) {
            max = e[i].salary;
            index = i;
        }
    }
    printf("\nHighest Salary Employee:\n");
    printf("ID: %d\n", e[index].id);
    printf("Name: %s\n", e[index].name);
    printf("Designation: %s\n", e[index].designation);
    printf("Salary: %.2f\n", e[index].salary);
}

void searchEmployee(struct Employee e[], int n) {
    int choice;
    printf("\nSearch by:\n1. ID\n2. Name\nChoose: ");
    scanf("%d", &choice);

    if(choice == 1) {
        int id, i, found = 0;
        printf("Enter ID: ");
        scanf("%d", &id);
        for(i = 0; i < n; i++) {
            if(e[i].id == id) {
                printf("\nFound:\n");
                printf("%d %s %s %.2f\n", e[i].id, e[i].name, e[i].designation, e[i].salary);
                found = 1;
                break;
            }
        }
        if(!found) printf("Not found\n");
    }

    else if(choice == 2) {
        char name[50];
        int i, found = 0;
        printf("Enter Name: ");
        scanf("%s", name);
        for(i = 0; i < n; i++) {
            if(strcmp(e[i].name, name) == 0) {
                printf("\nFound:\n");
                printf("%d %s %s %.2f\n", e[i].id, e[i].name, e[i].designation, e[i].salary);
                found = 1;
                break;
            }
        }
        if(!found) printf("Not found\n");
    }

    else {
        printf("Invalid choice\n");
    }
}

void bonusUpdate(struct Employee e[], int n, float threshold) {
    int i;
    for(i = 0; i < n; i++) {
        if(e[i].salary < threshold) {
            e[i].salary = e[i].salary * 1.10;
        }
    }
}

int main() {
    struct Employee e[100];
    int n, choice;

    printf("Enter number of employees: ");
    scanf("%d", &n);

    inputEmployees(e, n);

    do {
        printf("\n1. Display Employees\n");
        printf("2. Find Highest Salary\n");
        printf("3. Search Employee\n");
        printf("4. Add 10%% Bonus under 50000\n");
        printf("5. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                displayEmployees(e, n);
                break;
            case 2:
                findHighestSalary(e, n);
                break;
            case 3:
                searchEmployee(e, n);
                break;
            case 4:
                bonusUpdate(e, n, 50000);
                printf("Bonus applied.\n");
                break;
            case 5:
                break;
            default:
                printf("Invalid choice\n");
        }
    }
    while(choice != 5);

    return 0;
}
