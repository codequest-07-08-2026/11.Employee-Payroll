# Employee Payroll

## Project Overview

Employee Payroll is a console-based application that helps a small
company manage monthly payroll for its employees. It allows employee
records to be added along with their basic salary and hours worked, and
it automatically computes gross salary, tax deduction, and net salary
for each employee.

This project was built as a lightweight learning exercise in building
console applications with basic in-memory data management (no external
database is used — all data is stored in memory for the duration of the
program's execution).

## Existing Features

- **Add Employee** — Add a new employee record with an ID, name, basic
  salary, and hours worked for the month. Gross salary, tax, and net
  salary are computed automatically.
- **Update Employee Hours** — Update the number of hours worked for an
  existing employee.
- **Display All Employees** — View the full payroll list along with
  basic salary, gross salary, tax deducted, and net salary for each
  employee.
- **Display Highest Paid Employee** — View the employee with the
  highest net salary for the month.
- **Display Payroll Summary** — View a quick summary of total gross
  salary, total tax deducted, total net salary, and the average net
  salary across all employees.

## How to Run

### Java
```
cd java
javac Main.java
java Main
```

### Python
```
cd python
python3 main.py
```

### C
```
cd c
gcc main.c -o main
./main
```

## Rules

- All three implementations (Java, Python, C) behave identically.
- The application is menu-driven and reads input from the console.
- Data is stored in memory only; nothing is persisted between runs.
- Follow the on-screen prompts to interact with the system.

## Repository Structure

```
employee-payroll/
├── README.md
├── problem.md
├── sample_input.txt
├── sample_output.txt
├── java/
│   └── Main.java
├── python/
│   └── main.py
└── c/
    └── main.c
```
