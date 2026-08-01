# Problem Statement — Employee Payroll

## Task

You have been given a working console application called **Employee
Payroll**. Your task is to:

1. Read and understand the existing codebase (in the language of your
   choice — Java, Python, or C).
2. Identify and fix any issues you find while exploring the application's
   behavior.
3. Implement the new feature described below.
4. Make any small improvement you notice that would make the program run
   more efficiently, without rewriting the overall structure of the
   project.

You may work in **only one** of the three provided languages.

## New Feature Request

The current menu allows adding employees, updating hours, and viewing
payroll, the highest paid employee, and a payroll summary. However,
there is currently **no way to look up a single employee directly**.

Add a new menu option, **"Search Employee by ID"**, that:

- Prompts the user to enter an employee ID.
- Searches the payroll records for an employee with that ID.
- If found, displays the employee's ID, name, basic salary, gross
  salary, tax deducted, and net salary.
- If no employee with that ID exists, displays an appropriate message.

## Expected Behaviour

- The application should continue to support all of its existing
  functionality after your changes.
- The new "Search Employee by ID" option should be added to the menu
  and should be accessible like any other option.
- The program should behave consistently and predictably for normal
  use cases as well as edge cases (e.g., no employees at all, a single
  employee, searching for an ID that doesn't exist, etc.).
- The program should not crash under normal or boundary conditions.

## Input Format

The application is menu-driven. At each prompt, the user enters a number
corresponding to a menu option, followed by any additional information
requested (such as employee ID, name, basic salary, or hours worked),
each on its own line.

Menu options:
```
1. Add Employee
2. Update Employee Hours
3. Display All Employees
4. Display Highest Paid Employee
5. Display Payroll Summary
6. Search Employee by ID   (to be implemented by you)
0. Exit
```

## Output Format

The application prints prompts and results directly to the console,
matching the style already used by the rest of the program (see
`sample_output.txt` for the expected style/format of existing features).

## Example

**Sample interaction (existing functionality):**

```
Enter your choice: 1
Enter employee ID: 201
Enter employee name: David
Enter basic salary: 32000
Enter hours worked: 160
Employee added successfully with ID: 201
```

Refer to `sample_input.txt` and `sample_output.txt` for a complete
end-to-end example of expected program behavior.
