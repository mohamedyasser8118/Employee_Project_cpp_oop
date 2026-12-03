#include <iostream>
#include <cstring>
#include <cassert>
#include <conio.h>
#include "Employee.h"

using namespace std;

/**
 * @brief Comprehensive test suite for the Employee class and its helpers.
 *
 * Tests:
 *  1. Default & parameterized constructors + getters
 *  2. Employee setters (setID, setName, setSalary)
 *  3. Project management (add_project, set_num_of_projects, set_project, getters, bounds checks)
 *  4. Rule of Three (copy constructor, copy assignment operator=, self-assignment, destructor)
 *  5. Equality operator (operator==)
 *  6. Conversion operators (operator const char*, explicit operator int)
 *  7. Concatenation & bonus operators (member + and friend +)
 *  8. Increment operators (prefix ++e and postfix e++)
 *  9. Non-member helpers (total_salaries, print_employee, optional fill_employee)
 */
int main(int argc, char* argv[]) {
    // 1. Parameterized constructor & getters
    Employee e1(1, "mo", 1000);
    cout << "=== 1. Parameterized Constructor ===" << endl;
    print_employee(e1);
    assert(e1.getID() == 1);
    assert(strcmp(e1.getName(), "mo") == 0);
    assert(e1.getSalary() == 1000);
    assert(e1.get_num_of_projects() == 0);

    // 2. Default constructor & getters
    Employee e2;
    cout << "\n=== 2. Default Constructor ===" << endl;
    print_employee(e2);
    assert(e2.getID() == 0);
    assert(strcmp(e2.getName(), "") == 0);
    assert(e2.getSalary() == 0);
    assert(e2.get_num_of_projects() == 0);

    // 3. Employee setters (setID, setName, setSalary)
    Employee e3;
    e3.setID(3);
    e3.setName("Ali");
    e3.setSalary(5000);
    cout << "\n=== 3. Employee Setters ===" << endl;
    print_employee(e3);
    assert(e3.getID() == 3);
    assert(strcmp(e3.getName(), "Ali") == 0);
    assert(e3.getSalary() == 5000);

    // 4. Project management (add_project, set_num_of_projects, set_project, getters, bounds check)
    e1.add_project(101, "Payroll System", "Cairo");
    e1.add_project(102, "HR Portal", "Alexandria");
    cout << "\n=== 4. Project Management (add_project & getters) ===" << endl;
    print_employee(e1);
    assert(e1.get_num_of_projects() == 2);
    assert(e1.get_project_id(0) == 101);
    assert(strcmp(e1.get_project_name(0), "Payroll System") == 0);
    assert(strcmp(e1.get_project_location(0), "Cairo") == 0);
    assert(e1.get_project_id(1) == 102);
    assert(strcmp(e1.get_project_name(1), "HR Portal") == 0);
    assert(strcmp(e1.get_project_location(1), "Alexandria") == 0);

    // Out-of-bounds project access should return safe defaults (-1 / "")
    assert(e1.get_project_id(-1) == -1);
    assert(e1.get_project_id(5) == -1);
    assert(strcmp(e1.get_project_name(5), "") == 0);
    assert(strcmp(e1.get_project_location(5), "") == 0);

    // Resize and overwrite a specific project slot
    e1.set_num_of_projects(3);
    e1.set_project(2, 103, "Inventory App", "Giza");
    assert(e1.get_num_of_projects() == 3);
    assert(e1.get_project_id(2) == 103);
    assert(strcmp(e1.get_project_name(2), "Inventory App") == 0);
    assert(strcmp(e1.get_project_location(2), "Giza") == 0);

    // 5. Rule of Three: Copy constructor, copy assignment, self-assignment, and destructor
    Employee e_copy(e1);
    assert(e_copy == e1); // Identical deep copy
    e_copy.setName("Modified Copy");
    e_copy.set_project(0, 999, "Temp Project", "Remote");
    // Original e1 must remain unchanged after mutating e_copy
    assert(strcmp(e1.getName(), "mo") == 0);
    assert(e1.get_project_id(0) == 101);
    assert(strcmp(e1.get_project_name(0), "Payroll System") == 0);

    Employee e_assigned;
    e_assigned = e1;
    assert(e_assigned == e1);
    e_assigned = e_assigned; // Self-assignment guard check
    assert(e_assigned == e1);

    // Destructor test in inner scope
    {
        Employee temp_emp(99, "Temp", 2000);
        temp_emp.add_project(201, "Short Task", "Online");
    }

    cout << "\n=== 5. Rule of Three & Equality Operator ===" << endl;
    assert((e1 == e3) == 0);
    assert((e1 == e1) == 1);
    cout << "Deep copy, assignment, and equality checks passed." << endl;

    // 6. Conversion operators: operator const char*() and explicit operator int()
    const char* name_ptr = e1;
    int sal_val = (int)e1;
    cout << "\n=== 6. Conversion Operators ===" << endl;
    cout << "const char* conversion: " << name_ptr << ", int conversion: " << sal_val << endl;
    assert(strcmp(name_ptr, "mo") == 0);
    assert(sal_val == 1000);

    // 7. Member & Friend + operators
    char* combined_names = e1 + e3; // Returns newly allocated C-string
    Employee e_suffix = e1 + " Yasser";
    Employee e_prefix = "Eng. " + e1;
    Employee e_bonus_right = e1 + 500;
    Employee e_bonus_left = 500 + e1;

    cout << "\n=== 7. Operator+ Overloads ===" << endl;
    cout << "e1 + e3 names: " << combined_names << endl;
    cout << "e1 + \" Yasser\": " << e_suffix.getName() << endl;
    cout << "\"Eng. \" + e1: " << e_prefix.getName() << endl;
    cout << "e1 + 500 salary: " << e_bonus_right.getSalary() << endl;
    cout << "500 + e1 salary: " << e_bonus_left.getSalary() << endl;

    assert(strcmp(combined_names, "mo Ali") == 0);
    delete[] combined_names; // Free C-string allocated by operator+(const Employee&)
    assert(strcmp(e_suffix.getName(), "mo Yasser") == 0);
    assert(strcmp(e_prefix.getName(), "Eng. mo") == 0);
    assert(e_bonus_right.getSalary() == 1500);
    assert(e_bonus_left.getSalary() == 1500);

    // 8. Prefix and Postfix ++ operators
    Employee e_inc(10, "Sara", 7500);
    Employee prev = e_inc++; // Postfix: returns old state (7500), increments e_inc to 7501
    assert(prev.getSalary() == 7500);
    assert(e_inc.getSalary() == 7501);
    Employee& ref = ++e_inc; // Prefix: increments e_inc to 7502 and returns reference
    assert(e_inc.getSalary() == 7502);
    assert(&ref == &e_inc);

    cout << "\n=== 8. Increment Operators (++e / e++) ===" << endl;
    cout << "After postfix & prefix ++, Sara salary: " << e_inc.getSalary() << endl;

    cout << "\n=== 9. Comparison Operators (>, <, >=, <=, !=) ===" << endl;
    // Different salaries: e3 (salary 5000) > e1 (salary 1000)
    assert((e3 > e1) == 1);
    assert((e1 < e3) == 1);
    assert((e3 >= e1) == 1);
    assert((e1 <= e3) == 1);
    assert((e1 != e3) == 1);
    cout << "Higher salary check: " << e3.getName() << " (" << e3.getSalary()
         << ") > " << e1.getName() << " (" << e1.getSalary() << ")" << endl;

    // Equal salaries: employee with more projects wins
    Employee e_more_proj(20, "Omar", 5000);
    e_more_proj.add_project(301, "AI Module", "Cairo");
    e_more_proj.add_project(302, "Cloud Sync", "Giza");
    assert((e_more_proj > e3) == 1);  // Both have 5000 salary, Omar has 2 projects vs Ali's 0
    assert((e3 < e_more_proj) == 1);
    assert((e_more_proj >= e3) == 1);
    assert((e3 <= e_more_proj) == 1);
    cout << "Tie-breaker (equal salary, more projects): " << e_more_proj.getName()
         << " (" << e_more_proj.get_num_of_projects() << " projects) > "
         << e3.getName() << " (" << e3.get_num_of_projects() << " projects)" << endl;

    // 10. Non-member helper: total_salaries
    int salaries[] = { e1.getSalary(), e3.getSalary(), e_inc.getSalary() };
    int total = total_salaries(salaries, 3);
    cout << "\n=== 10. Helper Functions (total_salaries) ===" << endl;
    cout << "Total salaries: " << total << endl;
    assert(total == 1000 + 5000 + 7502);
    assert(total_salaries(nullptr, 3) == 0);
    assert(total_salaries(salaries, 0) == 0);

    cout << "\nAll Employee & Project tests passed!" << endl;

    // Keep terminal open until ESC (ASCII 27) is pressed
    if (!(argc > 1 && strcmp(argv[1], "--no-pause") == 0)) {
        cout << "\nPress ESC to exit..." << endl;
        while (_getch() != 27) {
        }
    }

    return 0;
}
