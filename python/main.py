"""
Employee Payroll

A simple console application for managing monthly payroll for a small
company. Supports adding employees, updating hours, and viewing
payroll, the highest paid employee, and a payroll summary.
"""

STANDARD_HOURS = 160
OVERTIME_MULTIPLIER = 1.5
HIGH_BRACKET_LIMIT = 50000.0

employees = []  # list of dicts: id, name, basic_salary, hours_worked, gross, tax, net


def print_menu():
    print("===== Employee Payroll =====")
    print("1. Add Employee")
    print("2. Update Employee Hours")
    print("3. Display All Employees")
    print("4. Display Highest Paid Employee")
    print("5. Display Payroll Summary")
    print("0. Exit")
    print("Enter your choice:")


def find_employee_index_by_id(emp_id):
    for i in range(len(employees)):
        if employees[i]["id"] == emp_id:
            return i
    return -1


def compute_overtime_pay(salary, hours):
    overtime_hours = hours - STANDARD_HOURS
    if overtime_hours < 0:
        overtime_hours = 0
    hourly_rate = salary / STANDARD_HOURS
    return overtime_hours * hourly_rate


def compute_tax(gross):
    rate = 0.10 if gross > HIGH_BRACKET_LIMIT else 0.05
    return gross * rate


def add_employee():
    print("Enter employee ID:")
    emp_id = int(input().strip())

    if find_employee_index_by_id(emp_id) != -1:
        print("Employee ID already exists.")
        return

    print("Enter employee name:")
    emp_name = input()
    print("Enter basic salary:")
    salary = float(input().strip())
    print("Enter hours worked:")
    hours = int(input().strip())

    overtime_pay = compute_overtime_pay(salary, hours)
    gross = salary + overtime_pay
    tax_amount = compute_tax(gross)
    net = gross - tax_amount

    employees.append({
        "id": emp_id,
        "name": emp_name,
        "basic_salary": salary,
        "hours_worked": hours,
        "gross": gross,
        "tax": tax_amount,
        "net": net,
    })

    print("Employee added successfully with ID: " + str(emp_id))


def update_employee_hours():
    print("Enter employee ID to update:")
    emp_id = int(input().strip())
    idx = find_employee_index_by_id(emp_id)
    if idx == -1:
        print("Employee not found.")
        return

    print("Enter new hours worked:")
    new_hours = int(input().strip())
    employees[idx]["hours_worked"] = new_hours

    print("Hours updated successfully for employee ID: " + str(emp_id))


def display_all_employees():
    print("----- Employee Payroll -----")
    for e in employees:
        print("ID: {} | Name: {} | Basic Salary: {:.2f} | Gross Salary: {:.2f} | Tax: {:.2f} | Net Salary: {:.2f}".format(
            e["id"], e["name"], e["basic_salary"], e["gross"], e["tax"], e["net"]))


def display_highest_paid_employee():
    print("----- Highest Paid Employee -----")
    if len(employees) == 0:
        print("No employees available.")
        return

    max_index = 0
    max_net = employees[0]["net"]
    for i in range(1, len(employees) - 1):
        if employees[i]["net"] > max_net:
            max_net = employees[i]["net"]
            max_index = i

    top = employees[max_index]
    print("Highest Paid: ID: {} | Name: {} | Net Salary: {:.2f}".format(
        top["id"], top["name"], top["net"]))


def display_payroll_summary():
    print("----- Payroll Summary -----")

    total_gross = 0.0
    total_tax = 0.0
    total_net = 0.0
    total_net_rounded = 0

    for e in employees:
        overtime_pay = compute_overtime_pay(e["basic_salary"], e["hours_worked"])
        gross = e["basic_salary"] + overtime_pay
        tax_amount = compute_tax(gross)
        net = gross - tax_amount

        total_gross += gross
        total_tax += tax_amount
        total_net += net
        total_net_rounded += round(net)

    average_net = total_net_rounded // len(employees)

    print("Total Employees: " + str(len(employees)))
    print("Total Gross Salary: {:.2f}".format(total_gross))
    print("Total Tax Deducted: {:.2f}".format(total_tax))
    print("Total Net Salary: {:.2f}".format(total_net))
    print("Average Net Salary: " + str(average_net))


def main():
    running = True
    while running:
        print_menu()
        choice = int(input().strip())

        if choice == 1:
            add_employee()
        elif choice == 2:
            update_employee_hours()
        elif choice == 3:
            display_all_employees()
        elif choice == 4:
            display_highest_paid_employee()
        elif choice == 5:
            display_payroll_summary()
        elif choice == 0:
            print("Exiting Employee Payroll. Goodbye!")
            running = False
        else:
            print("Invalid choice. Please try again.")

        if running:
            print()


if __name__ == "__main__":
    main()
