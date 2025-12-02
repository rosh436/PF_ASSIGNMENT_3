/*ABC Technologies is a mid-sized software company that wants to build a simple
system to manage its employees’ records. The HR department wants to store and analyze employee
data such as Employee ID, Name, Designation, and Salary. The company plans to use this system
to make quick HR decisions like salary review, promotions, and employee lookup.
ABC Technologies needs a structure that can hold an employee’s information. The HR team wants
to enter data for multiple employees at once. Write a C Code to input records for n employees using
a loop.
The HR manager wants to view all employee records in a readable format.
Design a function displayEmployees() that takes an array of employee structures and displays all
employee details neatly in a table-like format. The finance department needs to know who earns the
highest salary to evaluate seniority and bonuses. Write a function findHighestSalary() that finds and
displays the details of the employee with the highest salary. The HR wants to be able to search
employees either by ID or by name.
Design a function searchEmployee() that can:
? Search by ID (exact match), or
? Search by Name (case-sensitive string comparison).
If the company later wants to give a 10% salary bonus to employees whose salary is below a certain
threshold (say, 50,000), Explain how you could modify your existing program using a function with
structure arrays passed by reference to update salaries directly.*/
#include<stdio.h>
#include<string.h>
struct employeeData{
	char employee_name[20];
	int employee_id;
    char designation[20];
    int salary;
};
void displayEmployees(struct employeeData e[], int size);
void findHighestSalary(struct employeeData e[], int size);
void searchEmployee(struct employeeData e[], int size);
void salaryBonus(struct employeeData e[], int size);             //Arrays are already passed by reference, Arrays passed to functions decay to pointers
int main(){
	int n;
	printf("Enter the number of employees: ");
	scanf("%d", &n);
	struct employeeData e[n];
    int i;
    printf("-----ABC Technologies-----\n");
    printf("Enter the data for multiplr employees: \n");       //input records for n employees using a loop.
    for(i=0; i<n; i++){
        printf("Employee %d\n", i+1);
        printf("Enter the details: \n");
        printf("ID = ");
        scanf("%d", &e[i].employee_id);
        printf("Name = ");
        scanf("%s", e[i].employee_name);
        printf("Designation = ");
        scanf("%s", e[i].designation);
        printf("Salary = ");
        scanf("%d", &e[i].salary);
        printf("\n");
    }
    displayEmployees(e, n);
    searchEmployee(e, n);
    findHighestSalary(e, n);
    salaryBonus(e, n);
    printf("-----------------Updated salaries----------------");
    for(i = 0; i < n; i++){
        printf("\nID = %d  Salary = %d\n", e[i].employee_id, e[i].salary);
    }
    getchar();
    getchar();
    return 0;
}
void displayEmployees(struct employeeData e[], int size){
    int i;
    printf("-----------------EMPLOYEE DETAILS-------------------\n");
    printf("Employee no\tID\tName\tDesignation\tSalary\n");
    for(i = 0; i < size; i++){
        printf("%d\t\t%d\t%s\t%s\t\t%d\n", i+1, e[i].employee_id, e[i].employee_name, e[i].designation, e[i].salary);
    }
}
void searchEmployee(struct employeeData e[], int size){
    int i, choice;
    int searchId;
	char wordArray[10];
    printf("Do you want to search a name or an id?(name=1 and id=2)");
    scanf("%d", &choice);
    if(choice == 1){
    	int found = 0;
        printf("Enter the name you want to search: ");
        scanf("%s", wordArray);
        for(i = 0; i < size; i++){
            if(strcmp(e[i].employee_name, wordArray) == 0){
            	printf("Found: ID=%d, Name=%s, Salary=%d\n", e[i].employee_id, e[i].employee_name, e[i].salary);
                found = 1; 
                break;
            }
        }      
        if(!found)
          printf("The name is not found\n");
    }
    else if(choice == 2){
        int found = 0;
        printf("Enter the id you want to search in numbering format: ");
        scanf("%d", &searchId);
        for(i = 0; i < size; i++){
            if(e[i].employee_id == searchId){
                printf("The id %d is found!\n", searchId);
                found=1;
                break;
            } 
        }
        if(!found)
          printf("The id is not found\n");
    }
    else{
        printf("Not a valid choice!\n");
    }
    printf("\n");
}    
void findHighestSalary(struct employeeData e[], int size){
    int i, highest, highestIndex = 0;
    highest = e[0].salary;
    for(i = 1; i < size; i++){
        if(e[i].salary > highest){
           highest = e[i].salary;
           highestIndex = i;
        }
    }
    printf("Details of the employee having the highest salary: ");
    printf("\nID = %d\nName = %s\nDesignation = %s\nSalary = %d\n", e[highestIndex].employee_id, e[highestIndex].employee_name, e[highestIndex].designation, highest);
    printf("\n");
}
void salaryBonus(struct employeeData e[], int size){
    int i, threshold = 50000;                                                   //Since arrays are passed by reference, salaryBonus() function directly updates the salaries in the original array.                                                                             
    for(i = 0; i < size; i++){ 
        if(e[i].salary < threshold){
            e[i].salary = (e[i].salary*0.1)+e[i].salary;
        }
    }
    printf("\n");

}

