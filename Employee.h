#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "Project.h"

/**
 * @brief Base class representing an employee with personal info, manager link, and assigned projects.
 *
 * Demonstrates core C++ OOP principles:
 * - Encapsulation & protected inheritance for derived roles (e.g., Manager)
 * - Polymorphism via virtual destructor, clone(), getRole(), isManager(), and printDetails()
 * - Rule of Three (custom copy constructor, copy assignment, and virtual destructor)
 * - Operator overloading (member and friend operators)
 *
 * Uses only C-strings and `int` flags (`1`/`0`) — no `std::string` or `bool`.
 */
class Employee {
protected:
    int ID;
    char* name;
    int salary;
    int managerID;       // ID of supervising Manager (-1 if unassigned)
    int departmentID;    // ID of assigned Department partition (-1 if unassigned)
    Project* proj;
    int num_of_projects;

public:
    // --- Constructors & Virtual Destructor (Rule of Three) ---
    Employee();
    Employee(int ID, const char name[], int salary);
    Employee(const Employee& employee);
    virtual ~Employee();

    // --- Polymorphic Interface ---
    virtual Employee* clone() const;
    virtual const char* getRole() const;
    virtual int isManager() const;
    virtual int isProjectManager() const;
    virtual int calculateCompensation() const;
    virtual void printDetails() const;

    // --- Employee Getters ---
    int getID() const;
    const char* getName() const;
    int getSalary() const;
    int getManagerID() const;
    int getDepartmentID() const;
    int get_num_of_projects() const;

    // --- Safe Project Accessors (read-only, bounds-checked) ---
    int get_project_id(int index) const;
    const char* get_project_name(int index) const;
    const char* get_project_location(int index) const;
    int get_project_budget(int index) const;

    // --- Employee & Project Setters ---
    void setID(int id);
    void setName(const char name[]);
    void setSalary(int salary);
    void setManagerID(int mgrId);
    void setDepartmentID(int deptId);
    void set_num_of_projects(int num_of_projects);
    void set_project(int index, int id, const char* name, const char* location, int budget = 0);
    void add_project(int id, const char* name, const char* location, int budget = 0);

    // --- Project Sync Helpers (used by Company when assigning/updating/deleting projects) ---
    int has_project(int projId) const;
    int remove_project_by_id(int projId);
    int update_project_by_id(int projId, const char* name, const char* location, int budget);

    // Prints all assigned projects
    void print_projects() const;

    // --- Member Operators ---
    Employee& operator=(const Employee& other);          // Deep-copy assignment
    int operator==(const Employee& other) const;         // Compares ID, name, salary, and all projects (1 = equal, 0 = not equal)
    int operator!=(const Employee& other) const;         // Inequality comparison (1 = not equal, 0 = equal)
    int operator>(const Employee& other) const;          // Higher salary wins; if salaries are equal, more projects wins
    int operator<(const Employee& other) const;          // Lower salary (or fewer projects if salaries are equal)
    int operator>=(const Employee& other) const;         // Greater than or equal (salary, then project count)
    int operator<=(const Employee& other) const;         // Less than or equal (salary, then project count)
    operator const char*() const;                        // Implicit conversion to read-only C-string (name)
    explicit operator int() const;                       // Explicit conversion to int (salary); prevents + ambiguity
    char* operator+(const Employee& other) const;        // Concatenates both employee names (caller must delete[])
    Employee operator+(const char* suffix) const;        // Returns copy with suffix appended to name
    Employee operator+(int bonus) const;                 // Returns copy with bonus added to salary (emp + bonus)
    Employee& operator++();                              // Prefix ++: increments salary by 1
    Employee operator++(int);                            // Postfix ++: increments salary, returns previous state

    // --- Friend Operators (when left-hand operand is not an Employee) ---
    friend Employee operator+(const char* prefix, const Employee& e); // Prepend prefix to name
    friend Employee operator+(int bonus, const Employee& e);          // Add bonus to salary (bonus + emp)
};

// --- Non-member Helper Functions ---
Employee fill_employee(Employee emp);                    // Interactive console input for Employee + projects
int total_salaries(const int* salaries, int size);       // Sums an array of salaries
void print_employee(const Employee& emp);                // Polymorphically prints Employee / Manager details

#endif
