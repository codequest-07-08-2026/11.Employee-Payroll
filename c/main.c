/*
 * Employee Payroll
 *
 * A simple console application for managing monthly payroll for a small
 * company. Supports adding employees, updating hours, and viewing
 * payroll, the highest paid employee, and a payroll summary.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_EMPLOYEES 100
#define STANDARD_HOURS 160
#define OVERTIME_MULTIPLIER 1.5
#define HIGH_BRACKET_LIMIT 50000.0
#define NAME_LEN 100

int id[MAX_EMPLOYEES];
char employeeName[MAX_EMPLOYEES][NAME_LEN];
double basicSalary[MAX_EMPLOYEES];
int hoursWorked[MAX_EMPLOYEES];
double grossSalary[MAX_EMPLOYEES];
double tax[MAX_EMPLOYEES];
double netSalary[MAX_EMPLOYEES];
int employeeCount = 0;

void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    } else {
        buffer[0] = '\0';
    }
}

void printMenu() {
    printf("===== Employee Payroll =====\n");
    printf("1. Add Employee\n");
    printf("2. Update Employee Hours\n");
    printf("3. Display All Employees\n");
    printf("4. Display Highest Paid Employee\n");
    printf("5. Display Payroll Summary\n");
    printf("0. Exit\n");
    printf("Enter your choice:\n");
}

int findEmployeeIndexById(int empId) {
    int i;
    for (i = 0; i < employeeCount; i++) {
        if (id[i] == empId) {
            return i;
        }
    }
    return -1;
}

double computeOvertimePay(double salary, int hours) {
    int overtimeHours = hours - STANDARD_HOURS;
    if (overtimeHours < 0) {
        overtimeHours = 0;
    }
    double hourlyRate = salary / STANDARD_HOURS;
    return overtimeHours * hourlyRate;
}

double computeTax(double gross) {
    double rate = (gross > HIGH_BRACKET_LIMIT) ? 0.10 : 0.05;
    return gross * rate;
}

void addEmployee() {
    char idStr[NAME_LEN];
    char salaryStr[NAME_LEN];
    char hoursStr[NAME_LEN];
    int empId, hours;
    double salary, overtimePay, gross, taxAmount, net;

    printf("Enter employee ID:\n");
    readLine(idStr, NAME_LEN);
    empId = atoi(idStr);

    if (findEmployeeIndexById(empId) != -1) {
        printf("Employee ID already exists.\n");
        return;
    }

    printf("Enter employee name:\n");
    readLine(employeeName[employeeCount], NAME_LEN);

    printf("Enter basic salary:\n");
    readLine(salaryStr, NAME_LEN);
    salary = atof(salaryStr);

    printf("Enter hours worked:\n");
    readLine(hoursStr, NAME_LEN);
    hours = atoi(hoursStr);

    overtimePay = computeOvertimePay(salary, hours);
    gross = salary + overtimePay;
    taxAmount = computeTax(gross);
    net = gross - taxAmount;

    id[employeeCount] = empId;
    basicSalary[employeeCount] = salary;
    hoursWorked[employeeCount] = hours;
    grossSalary[employeeCount] = gross;
    tax[employeeCount] = taxAmount;
    netSalary[employeeCount] = net;
    employeeCount++;

    printf("Employee added successfully with ID: %d\n", empId);
}

void updateEmployeeHours() {
    char idStr[NAME_LEN];
    char hoursStr[NAME_LEN];
    int empId, idx, newHours;

    printf("Enter employee ID to update:\n");
    readLine(idStr, NAME_LEN);
    empId = atoi(idStr);

    idx = findEmployeeIndexById(empId);
    if (idx == -1) {
        printf("Employee not found.\n");
        return;
    }

    printf("Enter new hours worked:\n");
    readLine(hoursStr, NAME_LEN);
    newHours = atoi(hoursStr);
    hoursWorked[idx] = newHours;

    printf("Hours updated successfully for employee ID: %d\n", empId);
}

void displayAllEmployees() {
    int i;
    printf("----- Employee Payroll -----\n");
    for (i = 0; i < employeeCount; i++) {
        printf("ID: %d | Name: %s | Basic Salary: %.2f | Gross Salary: %.2f | Tax: %.2f | Net Salary: %.2f\n",
               id[i], employeeName[i], basicSalary[i], grossSalary[i], tax[i], netSalary[i]);
    }
}

void displayHighestPaidEmployee() {
    int maxIndex, i;
    double maxNet;

    printf("----- Highest Paid Employee -----\n");
    if (employeeCount == 0) {
        printf("No employees available.\n");
        return;
    }

    maxIndex = 0;
    maxNet = netSalary[0];
    for (i = 1; i < employeeCount - 1; i++) {
        if (netSalary[i] > maxNet) {
            maxNet = netSalary[i];
            maxIndex = i;
        }
    }

    printf("Highest Paid: ID: %d | Name: %s | Net Salary: %.2f\n",
           id[maxIndex], employeeName[maxIndex], netSalary[maxIndex]);
}

void displayPayrollSummary() {
    double totalGross = 0.0;
    double totalTax = 0.0;
    double totalNet = 0.0;
    long totalNetRounded = 0;
    long averageNet;
    int i;

    printf("----- Payroll Summary -----\n");

    for (i = 0; i < employeeCount; i++) {
        double overtimePay = computeOvertimePay(basicSalary[i], hoursWorked[i]);
        double gross = basicSalary[i] + overtimePay;
        double taxAmount = computeTax(gross);
        double net = gross - taxAmount;

        totalGross += gross;
        totalTax += taxAmount;
        totalNet += net;
        totalNetRounded += (long) llround(net);
    }

    averageNet = totalNetRounded / employeeCount;

    printf("Total Employees: %d\n", employeeCount);
    printf("Total Gross Salary: %.2f\n", totalGross);
    printf("Total Tax Deducted: %.2f\n", totalTax);
    printf("Total Net Salary: %.2f\n", totalNet);
    printf("Average Net Salary: %ld\n", averageNet);
}

int main() {
    int running = 1;
    char choiceStr[NAME_LEN];
    int choice;

    while (running) {
        printMenu();
        readLine(choiceStr, NAME_LEN);
        choice = atoi(choiceStr);

        switch (choice) {
            case 1:
                addEmployee();
                break;
            case 2:
                updateEmployeeHours();
                break;
            case 3:
                displayAllEmployees();
                break;
            case 4:
                displayHighestPaidEmployee();
                break;
            case 5:
                displayPayrollSummary();
                break;
            case 0:
                printf("Exiting Employee Payroll. Goodbye!\n");
                running = 0;
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        if (running) {
            printf("\n");
        }
    }

    return 0;
}
