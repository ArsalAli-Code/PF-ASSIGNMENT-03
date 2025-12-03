/*Explain how you could modify your existing program using a function with 
    structure arrays passed by reference to update salaries directly ?*/

/*By writing a function that accepts the array of employee structures 
    as a parameter—which C automatically passes by reference—you can alter
    the program.   To determine whether an employee's pay is below a set 
    threshold, you can loop through each employee within the function.   
    If this is the case, you immediately modify their compensation—for 
    example, by adding a 10% bonus. You don't need to return anything 
    or reassign values in main() because the array is passed by reference, 
    so any changes made inside the function instantly appear in the original
    records. This makes updating salaries simple and efficient.*/



#include <stdio.h>
#include <string.h>

struct Employee
{
    int id;
    char name[50];
    char designation[50];
    double salary;
};

void displayEmployees(struct Employee emp[], int n)
{
    printf("ID    Name               Designation        Salary\n");
    for (int i = 0; i < n; i++)
        printf("%-5d %-18s %-18s %.2f\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
}

void findHighestSalary(struct Employee emp[], int n)
{
    int idx = 0;
    for (int i = 1; i < n; i++)
        if (emp[i].salary > emp[idx].salary)
            idx = i;
    printf("Employee with highest salary:\n");
    printf("%-5d %-18s %-18s %.2f\n", emp[idx].id, emp[idx].name, emp[idx].designation, emp[idx].salary);
}

void searchEmployee(struct Employee emp[], int n)
{
    int choice;
    printf("Search by ID (1) or Name (2): ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        int id;
        printf("Enter ID to search: ");
        scanf("%d", &id);
        for (int i = 0; i < n; i++)
            if (emp[i].id == id)
            {
                printf("Employee found:\n");
                printf("%-5d %-18s %-18s %.2f\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
                return;
            }
        printf("Employee with ID %d not found.\n", id);
    }
    else if (choice == 2)
    {
        char name[50];
        printf("Enter Name to search: ");
        scanf("%s", name);
        for (int i = 0; i < n; i++)
            if (strcmp(emp[i].name, name) == 0)
            {
                printf("Employee found:\n");
                printf("%-5d %-18s %-18s %.2f\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
                return;
            }
        printf("Employee with Name %s not found.\n", name);
    }
    else
        printf("Invalid choice.\n");
}

void giveBonus(struct Employee emp[], int n, double threshold)
{
    for (int i = 0; i < n; i++)
        if (emp[i].salary < threshold)
            emp[i].salary *= 1.10;
}

int main()
{
    int n;
    printf("Enter number of employees: ");
    scanf("%d", &n);

    struct Employee emp[n];

    for (int i = 0; i < n; i++)
    {
        printf("Enter Information For Employee %d\n\n", i + 1);
        printf("Enter  ID : ");
        scanf("%d", &emp[i].id);
        printf("Enter Name : ");
        scanf("%s", emp[i].name);
        printf("Enter Designation: ");
        scanf("%s", emp[i].designation);
        printf("Enter Salary: ");
        scanf("%lf", &emp[i].salary);
    }

    displayEmployees(emp, n);
    findHighestSalary(emp, n);
    searchEmployee(emp, n);

    double threshold;
    printf("Enter salary threshold for 10%% bonus: ");
    scanf("%lf", &threshold);

    giveBonus(emp, n, threshold);

    printf("Updated employee records after bonus:\n");
    displayEmployees(emp, n);

    return 0;
}
