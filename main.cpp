#include <iostream>
#include <cstring>
#include <cassert>
#include <cstdio>
#include "Employee.h"
#include "Company.h"
#include "ConsoleUI.h"

using namespace std;

/**
 * @brief Runs all automated <cassert> tests for Employee and Company.
 *
 * Returns 0 if every assertion passes.
 */
static int run_all_tests() {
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

    assert(e1.get_project_id(-1) == -1);
    assert(e1.get_project_id(5) == -1);
    assert(strcmp(e1.get_project_name(5), "") == 0);
    assert(strcmp(e1.get_project_location(5), "") == 0);

    e1.set_num_of_projects(3);
    e1.set_project(2, 103, "Inventory App", "Giza");
    assert(e1.get_num_of_projects() == 3);
    assert(e1.get_project_id(2) == 103);
    assert(strcmp(e1.get_project_name(2), "Inventory App") == 0);
    assert(strcmp(e1.get_project_location(2), "Giza") == 0);

    // 5. Rule of Three: Copy constructor, copy assignment, self-assignment, and destructor
    Employee e_copy(e1);
    assert(e_copy == e1);
    e_copy.setName("Modified Copy");
    e_copy.set_project(0, 999, "Temp Project", "Remote");
    assert(strcmp(e1.getName(), "mo") == 0);
    assert(e1.get_project_id(0) == 101);
    assert(strcmp(e1.get_project_name(0), "Payroll System") == 0);

    Employee e_assigned;
    e_assigned = e1;
    assert(e_assigned == e1);
    e_assigned = e_assigned;
    assert(e_assigned == e1);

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
    char* combined_names = e1 + e3;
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
    delete[] combined_names;
    assert(strcmp(e_suffix.getName(), "mo Yasser") == 0);
    assert(strcmp(e_prefix.getName(), "Eng. mo") == 0);
    assert(e_bonus_right.getSalary() == 1500);
    assert(e_bonus_left.getSalary() == 1500);

    // 8. Prefix and Postfix ++ operators
    Employee e_inc(10, "Sara", 7500);
    Employee prev = e_inc++;
    assert(prev.getSalary() == 7500);
    assert(e_inc.getSalary() == 7501);
    Employee& ref = ++e_inc;
    assert(e_inc.getSalary() == 7502);
    assert(&ref == &e_inc);

    cout << "\n=== 8. Increment Operators (++e / e++) ===" << endl;
    cout << "After postfix & prefix ++, Sara salary: " << e_inc.getSalary() << endl;

    // 9. Comparison operators (>, <, >=, <=, !=)
    cout << "\n=== 9. Comparison Operators (>, <, >=, <=, !=) ===" << endl;
    assert((e3 > e1) == 1);
    assert((e1 < e3) == 1);
    assert((e3 >= e1) == 1);
    assert((e1 <= e3) == 1);
    assert((e1 != e3) == 1);
    cout << "Higher salary check: " << e3.getName() << " (" << e3.getSalary()
         << ") > " << e1.getName() << " (" << e1.getSalary() << ")" << endl;

    Employee e_more_proj(20, "Omar", 5000);
    e_more_proj.add_project(301, "AI Module", "Cairo");
    e_more_proj.add_project(302, "Cloud Sync", "Giza");
    assert((e_more_proj > e3) == 1);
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

    // 11. Company manager tests (CRUD, search, operators, analytics, Rule of Three)
    cout << "\n=== 11. Company Manager Tests ===" << endl;
    Company comp("TestCorp");
    assert(strcmp(comp.getCompanyName(), "TestCorp") == 0);
    assert(comp.getEmployeeCount() == 0);
    assert(comp.getTopPerformerIndex() == -1);

    assert(comp.addEmployee(e1) == 1);
    assert(comp.addEmployee(e1) == 0); // Duplicate ID rejected
    assert(comp.addEmployee(e3) == 1);
    assert(comp.addEmployee(e_more_proj) == 1);
    assert(comp.addEmployee(e_inc) == 1);
    assert(comp.addEmployee(Employee(50, "Nadia", 4200)) == 1); // Triggers dynamic resize
    assert(comp.getEmployeeCount() == 5);

    assert(comp.findIndexByID(3) == 1);
    assert(comp.findIndexByID(9999) == -1);
    assert(comp.findIndexByName("omar") == 2); // Case-insensitive match
    assert(comp.findIndexByName("nobody") == -1);

    assert(comp.updateEmployee(50, "Nadia Adel", 4500) == 1);
    assert(strcmp(comp.getEmployeeAt(4)->getName(), "Nadia Adel") == 0);
    assert(comp.getEmployeeAt(4)->getSalary() == 4500);

    assert(comp.giveBonus(3, 250) == 1);
    assert(comp.getEmployeeAt(1)->getSalary() == 5250);
    assert(comp.incrementSalary(3) == 1);
    assert(comp.getEmployeeAt(1)->getSalary() == 5251);

    assert(comp.addNamePrefix(50, "Dr. ") == 1);
    assert(comp.addNameSuffix(50, " PhD") == 1);
    assert(strcmp(comp.getEmployeeAt(4)->getName(), "Dr. Nadia Adel PhD") == 0);

    assert(comp.addProjectToEmployee(3, 401, "API Core", "Cairo") == 1);
    assert(comp.getEmployeeAt(1)->get_num_of_projects() == 1);
    assert(comp.updateEmployeeProject(3, 0, 402, "API v2", "Alex") == 1);
    assert(comp.getEmployeeAt(1)->get_project_id(0) == 402);
    assert(strcmp(comp.getEmployeeAt(1)->get_project_name(0), "API v2") == 0);

    assert(comp.getTotalPayroll() == 1000 + 5251 + 5000 + 7502 + 4500);
    assert(comp.getTotalProjects() == 3 + 1 + 2);
    assert(comp.getTopPerformerIndex() == 3); // Sara with salary 7502

    // Company Rule of Three deep copy check
    Company comp_copy(comp);
    Company comp_assign;
    comp_assign = comp;
    comp_assign = comp_assign;
    assert(comp_copy.removeEmployeeByID(50) == 1);
    assert(comp_copy.getEmployeeCount() == 4);
    assert(comp.getEmployeeCount() == 5); // Original unaffected
    assert(comp_assign.getEmployeeCount() == 5);

    cout << "Company CRUD, analytics, resize, and Rule of Three passed." << endl;
    cout << "\nAll Employee & Company tests passed!" << endl;
    return 0;
}

// --- Interactive UI Helper: Arrow-Key Employee Picker ---

static int pickEmployeeIndex(const Company& company, const ConsoleUI& ui, const char* title) {
    int n = company.getEmployeeCount();
    if (n <= 0) {
        ui.drawBanner(title, company.getCompanyName());
        ui.showMessage(6, "No employees in the company yet.", 1);
        ui.waitForEsc();
        return -1;
    }

    char (*labelsBuf)[96] = new char[n][96];
    const char** labels = new const char*[n];
    for (int i = 0; i < n; ++i) {
        const Employee* emp = company.getEmployeeAt(i);
        snprintf(labelsBuf[i], 96, "[ID:%d] %-20s | Salary: %d | Proj: %d",
                 emp->getID(), emp->getName(), emp->getSalary(), emp->get_num_of_projects());
        labels[i] = labelsBuf[i];
    }

    int choice = ui.showMenu(title, "Select an employee with Up/Down + Enter (ESC to cancel)", labels, n);
    delete[] labels;
    delete[] labelsBuf;
    return choice;
}

// --- Screen 1: Add Employee ---

static void screenAddEmployee(Company& company, const ConsoleUI& ui) {
    ui.drawBanner("ADD NEW EMPLOYEE", company.getCompanyName());

    int id = 0;
    char nameBuf[100];
    int salary = 0;
    int projCount = 0;

    ui.gotoxy(4, 5); cout << "Employee ID       :";
    ui.gotoxy(4, 6); cout << "Employee Name     :";
    ui.gotoxy(4, 7); cout << "Salary            :";
    ui.gotoxy(4, 8); cout << "Number of Projects:";

    if (ui.readInt(25, 5, 10, &id, 0, 0, 10) == 0) {
        ui.showMessage(12, "Cancelled.", 1);
        ui.waitForKey();
        return;
    }
    if (company.findIndexByID(id) != -1) {
        ui.showMessage(12, "Error: An employee with this ID already exists!", 1);
        ui.waitForKey();
        return;
    }
    if (ui.readLine(25, 6, 30, nameBuf, static_cast<int>(sizeof(nameBuf)), nullptr, 0, 10) == 0 ||
        nameBuf[0] == '\0') {
        ui.showMessage(12, "Cancelled or empty name.", 1);
        ui.waitForKey();
        return;
    }
    if (ui.readInt(25, 7, 10, &salary, 0, 0, 10) == 0) {
        ui.showMessage(12, "Cancelled.", 1);
        ui.waitForKey();
        return;
    }
    if (ui.readInt(25, 8, 4, &projCount, 1, 0, 10) == 0) {
        ui.showMessage(12, "Cancelled.", 1);
        ui.waitForKey();
        return;
    }

    Employee emp(id, nameBuf, salary);
    for (int i = 0; i < projCount; ++i) {
        ui.drawBanner("ADD EMPLOYEE PROJECTS", company.getCompanyName());
        ui.gotoxy(4, 5);
        cout << "Adding Project " << (i + 1) << " of " << projCount << " for " << emp.getName();

        int pid = 0;
        char pname[100];
        char ploc[100];

        ui.gotoxy(4, 7); cout << "Project ID        :";
        ui.gotoxy(4, 8); cout << "Project Name      :";
        ui.gotoxy(4, 9); cout << "Project Location  :";

        if (ui.readInt(25, 7, 10, &pid, 0, 0, 11) == 0) break;
        if (ui.readLine(25, 8, 30, pname, static_cast<int>(sizeof(pname)), nullptr, 0, 11) == 0) break;
        if (ui.readLine(25, 9, 30, ploc, static_cast<int>(sizeof(ploc)), nullptr, 0, 11) == 0) break;
        emp.add_project(pid, pname, ploc);
    }

    if (company.addEmployee(emp) != 0) {
        ui.showMessage(13, "Employee added successfully!", 0);
    } else {
        ui.showMessage(13, "Failed to add employee.", 1);
    }
    ui.waitForKey();
}

// --- Screen 2: Display All Employees & Details ---

static void screenDisplayAll(const Company& company, const ConsoleUI& ui) {
    while (1) {
        int idx = pickEmployeeIndex(company, ui, "ALL COMPANY EMPLOYEES");
        if (idx < 0) break;

        ui.drawBanner("EMPLOYEE DETAILS", company.getCompanyName());
        ui.gotoxy(2, 5);
        print_employee(*company.getEmployeeAt(idx));
        ui.waitForEsc("Press ESC to return to employee list...");
    }
}

// --- Screen 3: Search Employee ---

static void screenSearchEmployee(const Company& company, const ConsoleUI& ui) {
    const char* options[] = { "Search by Employee ID", "Search by Name (partial)" };
    int mode = ui.showMenu("SEARCH EMPLOYEE", company.getCompanyName(), options, 2);
    if (mode < 0) return;

    ui.drawBanner("SEARCH RESULTS", company.getCompanyName());
    if (mode == 0) {
        int id = 0;
        ui.gotoxy(4, 5); cout << "Enter Employee ID :";
        if (ui.readInt(25, 5, 10, &id, 0, 0, 7) == 0) return;

        int idx = company.findIndexByID(id);
        if (idx == -1) {
            ui.showMessage(9, "No employee found with that ID.", 1);
        } else {
            ui.gotoxy(2, 9);
            print_employee(*company.getEmployeeAt(idx));
        }
    } else {
        char query[64];
        ui.gotoxy(4, 5); cout << "Enter Name Query  :";
        if (ui.readLine(25, 5, 30, query, static_cast<int>(sizeof(query)), nullptr, 0, 7) == 0 ||
            query[0] == '\0') {
            return;
        }

        int foundCount = 0;
        int start = 0;
        ui.gotoxy(0, 9);
        while (1) {
            int idx = company.findIndexByName(query, start);
            if (idx == -1) break;
            print_employee(*company.getEmployeeAt(idx));
            cout << endl;
            ++foundCount;
            start = idx + 1;
        }
        if (foundCount == 0) {
            ui.showMessage(9, "No matching employees found.", 1);
        }
    }
    ui.waitForEsc();
}

// --- Screen 4: Modify Employee & Projects ---

static void screenModifyEmployee(Company& company, const ConsoleUI& ui) {
    int idx = pickEmployeeIndex(company, ui, "MODIFY EMPLOYEE");
    if (idx < 0) return;

    int empId = company.getEmployeeAt(idx)->getID();
    const char* actions[] = {
        "Edit Name & Salary",
        "Give Salary Bonus (+ operator)",
        "Increment Salary (++ operator)",
        "Add Prefix / Suffix to Name (+ operator)",
        "Add New Project",
        "Edit Existing Project"
    };

    while (1) {
        const Employee* emp = company.getEmployeeAt(company.findIndexByID(empId));
        if (emp == nullptr) break;

        char sub[96];
        snprintf(sub, sizeof(sub), "Editing [ID:%d] %s | Salary: %d | Projects: %d",
                 emp->getID(), emp->getName(), emp->getSalary(), emp->get_num_of_projects());
        int act = ui.showMenu("MODIFY EMPLOYEE", sub, actions, 6);
        if (act < 0) break;

        ui.drawBanner("MODIFY EMPLOYEE", sub);
        if (act == 0) {
            char nameBuf[100];
            int sal = emp->getSalary();
            ui.gotoxy(4, 5); cout << "New Name          :";
            ui.gotoxy(4, 6); cout << "New Salary        :";
            if (ui.readLine(25, 5, 30, nameBuf, static_cast<int>(sizeof(nameBuf)), emp->getName(), 0, 8) != 0 &&
                ui.readInt(25, 6, 10, &sal, 1, emp->getSalary(), 8) != 0) {
                company.updateEmployee(empId, nameBuf, sal);
                ui.showMessage(10, "Employee updated!", 0);
            } else {
                ui.showMessage(10, "Cancelled.", 1);
            }
        } else if (act == 1) {
            int bonus = 0;
            ui.gotoxy(4, 5); cout << "Bonus Amount      :";
            if (ui.readInt(25, 5, 10, &bonus, 0, 0, 7) != 0) {
                company.giveBonus(empId, bonus);
                ui.showMessage(9, "Bonus applied!", 0);
            }
        } else if (act == 2) {
            company.incrementSalary(empId);
            ui.showMessage(6, "Salary incremented by 1 (++emp).", 0);
        } else if (act == 3) {
            char tag[40];
            const char* posOpts[] = { "Add Prefix (e.g. \"Eng. \")", "Add Suffix (e.g. \" Jr.\")" };
            int pChoice = ui.showMenu("NAME AFFIX", sub, posOpts, 2);
            if (pChoice >= 0) {
                ui.drawBanner("NAME AFFIX", sub);
                ui.gotoxy(4, 5); cout << "Text to add       :";
                if (ui.readLine(25, 5, 25, tag, static_cast<int>(sizeof(tag)), nullptr, 0, 7) != 0) {
                    if (pChoice == 0) company.addNamePrefix(empId, tag);
                    else company.addNameSuffix(empId, tag);
                    ui.showMessage(9, "Name updated!", 0);
                }
            }
        } else if (act == 4) {
            int pid = 0;
            char pname[100];
            char ploc[100];
            ui.gotoxy(4, 5); cout << "Project ID        :";
            ui.gotoxy(4, 6); cout << "Project Name      :";
            ui.gotoxy(4, 7); cout << "Project Location  :";
            if (ui.readInt(25, 5, 10, &pid, 0, 0, 9) != 0 &&
                ui.readLine(25, 6, 30, pname, static_cast<int>(sizeof(pname)), nullptr, 0, 9) != 0 &&
                ui.readLine(25, 7, 30, ploc, static_cast<int>(sizeof(ploc)), nullptr, 0, 9) != 0) {
                company.addProjectToEmployee(empId, pid, pname, ploc);
                ui.showMessage(11, "Project added!", 0);
            }
        } else if (act == 5) {
            int pCount = emp->get_num_of_projects();
            if (pCount <= 0) {
                ui.showMessage(6, "This employee has no projects to edit.", 1);
            } else {
                int pIndex = 0;
                ui.gotoxy(4, 5);
                cout << "Project # (1-" << pCount << ")    :";
                if (ui.readInt(25, 5, 4, &pIndex, 1, 1, 10) != 0 && pIndex >= 1 && pIndex <= pCount) {
                    --pIndex;
                    int pid = emp->get_project_id(pIndex);
                    char pname[100];
                    char ploc[100];
                    ui.gotoxy(4, 6); cout << "Project ID        :";
                    ui.gotoxy(4, 7); cout << "Project Name      :";
                    ui.gotoxy(4, 8); cout << "Project Location  :";
                    if (ui.readInt(25, 6, 10, &pid, 1, pid, 10) != 0 &&
                        ui.readLine(25, 7, 30, pname, static_cast<int>(sizeof(pname)), emp->get_project_name(pIndex), 0, 10) != 0 &&
                        ui.readLine(25, 8, 30, ploc, static_cast<int>(sizeof(ploc)), emp->get_project_location(pIndex), 0, 10) != 0) {
                        company.updateEmployeeProject(empId, pIndex, pid, pname, ploc);
                        ui.showMessage(12, "Project updated!", 0);
                    }
                } else {
                    ui.showMessage(12, "Invalid project number.", 1);
                }
            }
        }
        ui.waitForKey();
    }
}

// --- Screen 5: Remove Employee ---

static void screenRemoveEmployee(Company& company, const ConsoleUI& ui) {
    int idx = pickEmployeeIndex(company, ui, "REMOVE EMPLOYEE");
    if (idx < 0) return;

    const Employee* emp = company.getEmployeeAt(idx);
    int empId = emp->getID();
    char prompt[96];
    snprintf(prompt, sizeof(prompt), "Delete [ID:%d] %s?", empId, emp->getName());

    const char* confirm[] = { "No, keep employee", "Yes, remove employee" };
    int ans = ui.showMenu("CONFIRM REMOVAL", prompt, confirm, 2);
    if (ans == 1) {
        ui.drawBanner("REMOVE EMPLOYEE", company.getCompanyName());
        if (company.removeEmployeeByID(empId) != 0) {
            ui.showMessage(6, "Employee removed successfully.", 0);
        } else {
            ui.showMessage(6, "Failed to remove employee.", 1);
        }
        ui.waitForKey();
    }
}

// --- Screen 6: Company Analytics & Employee Comparison ---

static void screenAnalytics(const Company& company, const ConsoleUI& ui) {
    ui.drawBanner("COMPANY ANALYTICS & COMPARISON", company.getCompanyName());

    ui.gotoxy(4, 5);
    cout << "Total Employees : " << company.getEmployeeCount();
    ui.gotoxy(4, 6);
    cout << "Total Payroll   : " << company.getTotalPayroll();
    ui.gotoxy(4, 7);
    cout << "Total Projects  : " << company.getTotalProjects();

    int topIdx = company.getTopPerformerIndex();
    ui.drawDivider(9);
    if (topIdx != -1) {
        ui.gotoxy(4, 10);
        ui.setColor(ConsoleUI::CLR_HEADER);
        cout << "Top Performer (via Employee operator>):";
        ui.resetColor();
        ui.gotoxy(2, 11);
        print_employee(*company.getEmployeeAt(topIdx));
    } else {
        ui.showMessage(10, "No employees available for analytics.", 1);
    }

    if (company.getEmployeeCount() >= 2) {
        const char* opts[] = { "Return to Main Menu", "Compare Two Employees (>, <, ==, +)" };
        ui.waitForKey("Press any key for comparison options...");
        if (ui.showMenu("EMPLOYEE COMPARISON", company.getCompanyName(), opts, 2) == 1) {
            int i1 = pickEmployeeIndex(company, ui, "PICK FIRST EMPLOYEE");
            int i2 = (i1 >= 0) ? pickEmployeeIndex(company, ui, "PICK SECOND EMPLOYEE") : -1;
            if (i1 >= 0 && i2 >= 0) {
                const Employee* a = company.getEmployeeAt(i1);
                const Employee* b = company.getEmployeeAt(i2);
                char* joined = (*a) + (*b);

                ui.drawBanner("COMPARISON RESULT", company.getCompanyName());
                ui.gotoxy(4, 5); cout << a->getName() << " vs " << b->getName();
                ui.gotoxy(4, 7);
                if ((*a == *b) != 0) {
                    cout << "Result: Both records are IDENTICAL (operator==).";
                } else if ((*a > *b) != 0) {
                    cout << "Winner (operator>): " << a->getName() << " (higher salary / projects)";
                } else if ((*b > *a) != 0) {
                    cout << "Winner (operator>): " << b->getName() << " (higher salary / projects)";
                } else {
                    cout << "Tie: Equal salary and equal number of projects.";
                }
                ui.gotoxy(4, 9);
                cout << "Combined Names (e1 + e2): " << joined;
                delete[] joined;
                ui.waitForEsc();
            }
        }
    } else {
        ui.waitForEsc();
    }
}

// --- Screen 7: Run Automated Unit Tests ---

static void screenRunTests(const ConsoleUI& ui) {
    ui.drawBanner("AUTOMATED UNIT TESTS", "Verifying Employee & Company classes");
    ui.gotoxy(0, 5);
    run_all_tests();
    ui.waitForEsc();
}

// --- Main Entry Point ---

int main(int argc, char* argv[]) {
    if (argc > 1 && strcmp(argv[1], "--test") == 0) {
        return run_all_tests();
    }

    ConsoleUI ui;
    Company company("TechCorp Solutions");
    company.seedSampleData();

    const char* menuItems[] = {
        "Add New Employee",
        "Display All Employees & Projects",
        "Search Employee (ID / Name)",
        "Modify Employee / Manage Projects",
        "Remove Employee",
        "Company Analytics & Compare",
        "Run Automated Unit Tests",
        "Exit"
    };

    while (1) {
        char subtitle[96];
        snprintf(subtitle, sizeof(subtitle), "%s | Employees: %d | Payroll: %d | Projects: %d",
                 company.getCompanyName(), company.getEmployeeCount(),
                 company.getTotalPayroll(), company.getTotalProjects());

        int choice = ui.showMenu("COMPANY HR MANAGEMENT SYSTEM", subtitle, menuItems, 8);
        if (choice == -1 || choice == 7) {
            ui.drawBanner("GOODBYE", company.getCompanyName());
            ui.showMessage(5, "Exiting Company HR Management System.", 0);
            ui.gotoxy(0, 8);
            break;
        }

        switch (choice) {
            case 0: screenAddEmployee(company, ui); break;
            case 1: screenDisplayAll(company, ui); break;
            case 2: screenSearchEmployee(company, ui); break;
            case 3: screenModifyEmployee(company, ui); break;
            case 4: screenRemoveEmployee(company, ui); break;
            case 5: screenAnalytics(company, ui); break;
            case 6: screenRunTests(ui); break;
            default: break;
        }
    }

    return 0;
}
