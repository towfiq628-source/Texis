#include <stdio.h>
#include <string.h>

void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

struct Staff {
    int staffID;
    char staffName[60];
    char post[40];
    char bloodGroup[5];
    float monthlySalary;
    int workingYears;
};

struct Department {
    char deptName[50];
    char deptHead[50];
    int totalStaff;
    struct Staff members[50];
};

struct Company {
    char companyName[50];
    char city[60];
    char founder[60];
    int totalDept;
    struct Department deptList[5];
};

int main() {
    struct Company myCompany;
    int i, j, choice, searchID, found;
    float maxSalary;
    int max_i, max_j;

    printf("Enter Company Name: ");
    fgets(myCompany.companyName, 50, stdin);
    myCompany.companyName[strcspn(myCompany.companyName, "\n")] = 0;

    printf("Enter City: ");
    fgets(myCompany.city, 60, stdin);
    myCompany.city[strcspn(myCompany.city, "\n")] = 0;

    printf("Enter Founder Name: ");
    fgets(myCompany.founder, 60, stdin);
    myCompany.founder[strcspn(myCompany.founder, "\n")] = 0;

    printf("How many Departments? (max 5): ");
    scanf("%d", &myCompany.totalDept);
    clearInput();

    for (i = 0; i < myCompany.totalDept; i++) {
        printf("\n--- Department %d ---\n", i + 1);
        printf("Department Name: ");
        fgets(myCompany.deptList[i].deptName, 50, stdin);
        myCompany.deptList[i].deptName[strcspn(myCompany.deptList[i].deptName, "\n")] = 0;

        printf("Department Head: ");
        fgets(myCompany.deptList[i].deptHead, 50, stdin);
        myCompany.deptList[i].deptHead[strcspn(myCompany.deptList[i].deptHead, "\n")] = 0;

        printf("How many Staff in this dept? (max 50): ");
        scanf("%d", &myCompany.deptList[i].totalStaff);
        clearInput();

        for (j = 0; j < myCompany.deptList[i].totalStaff; j++) {
            printf("\n Staff %d:\n", j + 1);
            printf(" ID: ");
            scanf("%d", &myCompany.deptList[i].members[j].staffID);
            clearInput();

            printf(" Name: ");
            fgets(myCompany.deptList[i].members[j].staffName, 60, stdin);
            myCompany.deptList[i].members[j].staffName[strcspn(myCompany.deptList[i].members[j].staffName, "\n")] = 0;

            printf(" Post/Designation: ");
            fgets(myCompany.deptList[i].members[j].post, 40, stdin);
            myCompany.deptList[i].members[j].post[strcspn(myCompany.deptList[i].members[j].post, "\n")] = 0;

            printf(" Blood Group: ");
            fgets(myCompany.deptList[i].members[j].bloodGroup, 5, stdin);
            myCompany.deptList[i].members[j].bloodGroup[strcspn(myCompany.deptList[i].members[j].bloodGroup, "\n")] = 0;
            clearInput();

            printf(" Monthly Salary: ");
            scanf("%f", &myCompany.deptList[i].members[j].monthlySalary);
            clearInput();

            printf(" Working Years: ");
            scanf("%d", &myCompany.deptList[i].members[j].workingYears);
            clearInput();
        }
    }

    while (1) {
        printf("\n===== MENU =====\n");
        printf("1. Display All Company Details\n");
        printf("2. Search Staff by ID\n");
        printf("3. Highest Salary Staff\n");
        printf("4. Display Department Wise\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        clearInput();

        if (choice == 1) {
            printf("\nCompany: %s\nCity: %s\nFounder: %s\n", myCompany.companyName, myCompany.city, myCompany.founder);
            for (i = 0; i < myCompany.totalDept; i++) {
                printf("\n-- Department: %s | Head: %s | Total Staff: %d --\n", myCompany.deptList[i].deptName, myCompany.deptList[i].deptHead, myCompany.deptList[i].totalStaff);
                for (j = 0; j < myCompany.deptList[i].totalStaff; j++) {
                    printf("ID: %d | Name: %s | Post: %s | Blood: %s | Salary: %.2f | Years: %d\n",
                        myCompany.deptList[i].members[j].staffID,
                        myCompany.deptList[i].members[j].staffName,
                        myCompany.deptList[i].members[j].post,
                        myCompany.deptList[i].members[j].bloodGroup,
                        myCompany.deptList[i].members[j].monthlySalary,
                        myCompany.deptList[i].members[j].workingYears);
                }
            }
        }
        else if (choice == 2) {
            printf("Enter Staff ID: ");
            scanf("%d", &searchID);
            clearInput();
            found = 0;
            for (i = 0; i < myCompany.totalDept; i++) {
                for (j = 0; j < myCompany.deptList[i].totalStaff; j++) {
                    if (myCompany.deptList[i].members[j].staffID == searchID) {
                        printf("Found in Department: %s\n", myCompany.deptList[i].deptName);
                        printf("Name: %s, Post: %s, Salary: %.2f\n", myCompany.deptList[i].members[j].staffName, myCompany.deptList[i].members[j].post, myCompany.deptList[i].members[j].monthlySalary);
                        found = 1;
                    }
                }
            }
            if (!found) printf("Not Found!\n");
        }
        else if (choice == 3) {
            maxSalary = -1;
            for (i = 0; i < myCompany.totalDept; i++) {
                for (j = 0; j < myCompany.deptList[i].totalStaff; j++) {
                    if (myCompany.deptList[i].members[j].monthlySalary > maxSalary) {
                        maxSalary = myCompany.deptList[i].members[j].monthlySalary;
                        max_i = i; max_j = j;
                    }
                }
            }
            printf("Highest Salary: %s | Post: %s | Salary: %.2f | Dept: %s\n", myCompany.deptList[max_i].members[max_j].staffName, myCompany.deptList[max_i].members[max_j].post, maxSalary, myCompany.deptList[max_i].deptName);
        }
        else if (choice == 4) {
            for (i = 0; i < myCompany.totalDept; i++) {
                printf("\nDepartment: %s\n", myCompany.deptList[i].deptName);
                for (j = 0; j < myCompany.deptList[i].totalStaff; j++) {
                    printf("  %s - %s\n", myCompany.deptList[i].members[j].staffName, myCompany.deptList[i].members[j].post);
                }
            }
        }
        else if (choice == 5) {
            break;
        }
        else {
            printf("Invalid choice!\n");
        }
    }
    return 0;
}
