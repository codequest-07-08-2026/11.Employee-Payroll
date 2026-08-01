import java.util.Scanner;

/**
 * Employee Payroll
 *
 * A simple console application for managing monthly payroll for a small
 * company. Supports adding employees, updating hours, and viewing
 * payroll, the highest paid employee, and a payroll summary.
 */
public class Main {

    static final int MAX_EMPLOYEES = 100;
    static final int STANDARD_HOURS = 160;
    static final double OVERTIME_MULTIPLIER = 1.5;
    static final double HIGH_BRACKET_LIMIT = 50000.0;

    static int[] id = new int[MAX_EMPLOYEES];
    static String[] name = new String[MAX_EMPLOYEES];
    static double[] basicSalary = new double[MAX_EMPLOYEES];
    static int[] hoursWorked = new int[MAX_EMPLOYEES];
    static double[] grossSalary = new double[MAX_EMPLOYEES];
    static double[] tax = new double[MAX_EMPLOYEES];
    static double[] netSalary = new double[MAX_EMPLOYEES];
    static int employeeCount = 0;

    static Scanner scanner = new Scanner(System.in);

    public static void main(String[] args) {
        boolean running = true;
        while (running) {
            printMenu();
            int choice = Integer.parseInt(scanner.nextLine().trim());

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
                    System.out.println("Exiting Employee Payroll. Goodbye!");
                    running = false;
                    break;
                default:
                    System.out.println("Invalid choice. Please try again.");
            }
            if (running) {
                System.out.println();
            }
        }
    }

    static void printMenu() {
        System.out.println("===== Employee Payroll =====");
        System.out.println("1. Add Employee");
        System.out.println("2. Update Employee Hours");
        System.out.println("3. Display All Employees");
        System.out.println("4. Display Highest Paid Employee");
        System.out.println("5. Display Payroll Summary");
        System.out.println("0. Exit");
        System.out.println("Enter your choice:");
    }

    static int findEmployeeIndexById(int empId) {
        for (int i = 0; i < employeeCount; i++) {
            if (id[i] == empId) {
                return i;
            }
        }
        return -1;
    }

    static double computeOvertimePay(double salary, int hours) {
        int overtimeHours = hours - STANDARD_HOURS;
        if (overtimeHours < 0) {
            overtimeHours = 0;
        }
        double hourlyRate = salary / STANDARD_HOURS;
        return overtimeHours * hourlyRate;
    }

    static double computeTax(double gross) {
        double rate = (gross > HIGH_BRACKET_LIMIT) ? 0.10 : 0.05;
        return gross * rate;
    }

    static void addEmployee() {
        System.out.println("Enter employee ID:");
        int empId = Integer.parseInt(scanner.nextLine().trim());

        if (findEmployeeIndexById(empId) != -1) {
            System.out.println("Employee ID already exists.");
            return;
        }

        System.out.println("Enter employee name:");
        String empName = scanner.nextLine();
        System.out.println("Enter basic salary:");
        double salary = Double.parseDouble(scanner.nextLine().trim());
        System.out.println("Enter hours worked:");
        int hours = Integer.parseInt(scanner.nextLine().trim());

        double overtimePay = computeOvertimePay(salary, hours);
        double gross = salary + overtimePay;
        double taxAmount = computeTax(gross);
        double net = gross - taxAmount;

        id[employeeCount] = empId;
        name[employeeCount] = empName;
        basicSalary[employeeCount] = salary;
        hoursWorked[employeeCount] = hours;
        grossSalary[employeeCount] = gross;
        tax[employeeCount] = taxAmount;
        netSalary[employeeCount] = net;
        employeeCount++;

        System.out.println("Employee added successfully with ID: " + empId);
    }

    static void updateEmployeeHours() {
        System.out.println("Enter employee ID to update:");
        int empId = Integer.parseInt(scanner.nextLine().trim());
        int idx = findEmployeeIndexById(empId);
        if (idx == -1) {
            System.out.println("Employee not found.");
            return;
        }

        System.out.println("Enter new hours worked:");
        int newHours = Integer.parseInt(scanner.nextLine().trim());
        hoursWorked[idx] = newHours;

        System.out.println("Hours updated successfully for employee ID: " + empId);
    }

    static void displayAllEmployees() {
        System.out.println("----- Employee Payroll -----");
        for (int i = 0; i < employeeCount; i++) {
            System.out.printf("ID: %d | Name: %s | Basic Salary: %.2f | Gross Salary: %.2f | Tax: %.2f | Net Salary: %.2f%n",
                    id[i], name[i], basicSalary[i], grossSalary[i], tax[i], netSalary[i]);
        }
    }

    static void displayHighestPaidEmployee() {
        System.out.println("----- Highest Paid Employee -----");
        if (employeeCount == 0) {
            System.out.println("No employees available.");
            return;
        }

        int maxIndex = 0;
        double maxNet = netSalary[0];
        for (int i = 1; i < employeeCount - 1; i++) {
            if (netSalary[i] > maxNet) {
                maxNet = netSalary[i];
                maxIndex = i;
            }
        }

        System.out.printf("Highest Paid: ID: %d | Name: %s | Net Salary: %.2f%n",
                id[maxIndex], name[maxIndex], netSalary[maxIndex]);
    }

    static void displayPayrollSummary() {
        System.out.println("----- Payroll Summary -----");

        double totalGross = 0;
        double totalTax = 0;
        long totalNetRounded = 0;
        double totalNet = 0;

        for (int i = 0; i < employeeCount; i++) {
            double overtimePay = computeOvertimePay(basicSalary[i], hoursWorked[i]);
            double gross = basicSalary[i] + overtimePay;
            double taxAmount = computeTax(gross);
            double net = gross - taxAmount;

            totalGross += gross;
            totalTax += taxAmount;
            totalNet += net;
            totalNetRounded += Math.round(net);
        }

        long averageNet = totalNetRounded / employeeCount;

        System.out.println("Total Employees: " + employeeCount);
        System.out.printf("Total Gross Salary: %.2f%n", totalGross);
        System.out.printf("Total Tax Deducted: %.2f%n", totalTax);
        System.out.printf("Total Net Salary: %.2f%n", totalNet);
        System.out.println("Average Net Salary: " + averageNet);
    }
}
