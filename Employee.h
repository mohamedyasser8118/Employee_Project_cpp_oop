#ifndef EMPLOYEE_H
#define EMPLOYEE_H

/**
 * @brief Represents an employee with encapsulated personal info and assigned projects.
 *
 * Demonstrates core C++ OOP principles:
 * - Encapsulation (private data and private nested struct `projects`)
 * - Rule of Three (custom copy constructor, copy assignment, and destructor)
 * - Operator overloading (member and friend operators)
 */
class Employee {
private:
    /**
     * @brief Private nested struct representing a single project assigned to an Employee.
     *
     * Kept private so external code cannot instantiate or mutate `projects` directly.
     * Manages its own dynamic memory (`name` and `location`) via Rule of Three.
     */
    struct projects {
        int ID;
        char* name;
        char* location;

        projects();
        projects(int id, const char* name, const char* location);
        projects(const projects& other);
        projects& operator=(const projects& other);
        ~projects();

        int operator==(const projects& other) const;
        void set(int id, const char* name, const char* location);
        void print() const;
    };

    int ID;
    char* name;
    int salary;
    projects* proj;
    int num_of_projects;

public:
    // --- Constructors & Destructor (Rule of Three) ---
    Employee();
    Employee(int ID, const char name[], int salary);
    Employee(const Employee& employee);
    ~Employee();

    // --- Employee Getters ---
    int getID() const;
    const char* getName() const;
    int getSalary() const;
    int get_num_of_projects() const;

    // --- Safe Project Accessors (read-only, bounds-checked) ---
    int get_project_id(int index) const;
    const char* get_project_name(int index) const;
    const char* get_project_location(int index) const;

    // --- Employee & Project Setters ---
    void setID(int id);
    void setName(const char name[]);
    void setSalary(int salary);
    void set_num_of_projects(int num_of_projects);
    void set_project(int index, int id, const char* name, const char* location);
    void add_project(int id, const char* name, const char* location);

    // Prints all assigned projects without exposing the private `projects` type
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
void print_employee(const Employee& emp);                // Prints full Employee details and projects

#endif
