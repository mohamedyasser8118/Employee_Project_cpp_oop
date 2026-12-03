#include <iostream>
#include <cstring>
#include <cassert>
#include <cstdio>
#include "Project.h"
#include "Employee.h"
#include "Manager.h"
#include "Company.h"
#include "ConsoleUI.h"

using namespace std;

/**
 * @brief Runs all automated <cassert> tests for Employee, Project, Manager, and Company.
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

    // 12. Stage 4 Tests: First-Class Project, Manager Inheritance/Polymorphism, Hierarchy & Integrity
    cout << "\n=== 12. Stage 4: Project, Manager & Hierarchy Tests ===" << endl;

    // 12a. First-class Project Rule of Three & member management
    Project p1(10, "Core ERP", "Cairo", 80000);
    p1.setManagerID(500);
    assert(p1.addMember(1) == 1);
    assert(p1.addMember(1) == 0); // Duplicate member rejected
    assert(p1.addMember(2) == 1);
    assert(p1.getMemberCount() == 2);
    assert(p1.hasMember(1) == 1);
    assert(p1.getMemberID(1) == 2);
    assert(p1.getMemberID(5) == -1);

    Project p_copy(p1);
    Project p_assign;
    p_assign = p1;
    p_assign = p_assign;
    assert(p_copy == p1);
    assert(p_assign == p1);
    assert(p_copy.removeMember(1) == 1);
    assert(p_copy.getMemberCount() == 1);
    assert(p1.getMemberCount() == 2); // Deep copy intact
    p_copy.setBudget(95000);
    assert((p_copy != p1) == 1);

    // 12b. Manager inheritance & polymorphism
    Manager m1(500, "Karim", 25000, "Engineering");
    assert(strcmp(m1.getRole(), "Manager") == 0);
    assert(m1.isManager() == 1);
    assert(strcmp(m1.getDepartment(), "Engineering") == 0);
    m1.setDepartment("Platform");
    assert(strcmp(m1.getDepartment(), "Platform") == 0);
    assert(m1.addTeamMember(1) == 1);
    assert(m1.addTeamMember(500) == 0); // Cannot manage self
    assert(m1.addManagedProject(10) == 1);

    Employee* polyPtr = m1.clone();
    assert(polyPtr->isManager() == 1);
    assert(strcmp(polyPtr->getRole(), "Manager") == 0);
    delete polyPtr;

    // 12c. Company catalog, Manager project responsibility & Employee team hierarchy
    Company org("Stage4 Corp");
    assert(org.addManager(Manager(100, "Boss One", 30000, "Backend")) == 1);
    assert(org.addManager(Manager(101, "Boss Two", 28000, "Frontend")) == 1);
    assert(org.addEmployee(Employee(200, "Dev A", 12000)) == 1);
    assert(org.addEmployee(Employee(201, "Dev B", 13000)) == 1);
    assert(org.getManagerCount() == 2);
    assert(org.getEmployeeCount() == 4);

    // Assign employees under managers (reject invalid / self-assignment)
    assert(org.assignEmployeeToManager(200, 201) == 0); // 201 is not a Manager
    assert(org.assignEmployeeToManager(100, 100) == 0); // Self-assignment rejected
    assert(org.assignEmployeeToManager(200, 100) == 1);
    assert(org.assignEmployeeToManager(201, 100) == 1);
    assert(org.getManagerByID(100)->getTeamCount() == 2);
    assert(org.getEmployeeAt(org.findIndexByID(200))->getManagerID() == 100);

    // Reassign 201 from Boss One (100) to Boss Two (101)
    assert(org.assignEmployeeToManager(201, 101) == 1);
    assert(org.getManagerByID(100)->getTeamCount() == 1);
    assert(org.getManagerByID(101)->getTeamCount() == 1);
    assert(org.getEmployeeAt(org.findIndexByID(201))->getManagerID() == 101);

    // Company creates projects, assigns manager, assigns employees, updates & syncs
    assert(org.addProject(Project(1, "Billing API", "Cairo", 50000)) == 1);
    assert(org.addProject(Project(1, "Duplicate", "Giza", 1000)) == 0);
    assert(org.getProjectCount() == 1);
    assert(org.assignProjectManager(1, 200) == 0); // 200 is not a Manager
    assert(org.assignProjectManager(1, 100) == 1);
    assert(org.getProjectAt(0)->getManagerID() == 100);
    assert(org.getManagerByID(100)->hasManagedProject(1) == 1);

    // Reassign project 1 to Boss Two (101) -> Boss One loses responsibility
    assert(org.assignProjectManager(1, 101) == 1);
    assert(org.getManagerByID(100)->hasManagedProject(1) == 0);
    assert(org.getManagerByID(101)->hasManagedProject(1) == 1);

    // Assign employees to project 1 & verify updateProject syncs copies
    assert(org.assignProjectToEmployee(1, 200) == 1);
    assert(org.assignProjectToEmployee(1, 201) == 1);
    assert(org.getProjectAt(0)->getMemberCount() == 2);
    assert(org.updateProject(1, "Billing API v2", "Alexandria", 75000) == 1);
    assert(strcmp(org.getEmployeeAt(org.findIndexByID(200))->get_project_name(0), "Billing API v2") == 0);
    assert(org.getEmployeeAt(org.findIndexByID(200))->get_project_budget(0) == 75000);

    // Company polymorphic Rule of Three + non-slicing bonus check
    Company org_copy(org);
    assert(org_copy.getManagerByID(101) != nullptr);
    assert(org_copy.giveBonus(101, 2000) == 1);
    assert(org_copy.getManagerByID(101) != nullptr); // Still a Manager after bonus!
    assert(org_copy.getManagerByID(101)->getSalary() == 30000);
    assert(org.getManagerByID(101)->getSalary() == 28000); // Original unaffected

    // Referential integrity: removing Manager 101 clears subordinate & project links
    assert(org.removeEmployeeByID(101) == 1);
    assert(org.getEmployeeAt(org.findIndexByID(201))->getManagerID() == -1);
    assert(org.getProjectAt(0)->getManagerID() == -1);
    assert(org.getProjectAt(0)->hasMember(101) == 0);

    // Remove employee 200 from project 1, then delete project 1
    assert(org.removeEmployeeFromProject(1, 200) == 1);
    assert(org.getEmployeeAt(org.findIndexByID(200))->get_num_of_projects() == 0);
    assert(org.assignProjectToEmployee(1, 201) == 1);
    assert(org.removeProjectByID(1) == 1);
    assert(org.getProjectCount() == 0);
    assert(org.getEmployeeAt(org.findIndexByID(201))->get_num_of_projects() == 0);

    cout << "Project, Manager inheritance, hierarchy & integrity checks passed." << endl;
    cout << "\nAll Employee, Project, Manager & Company tests passed!" << endl;
    return 0;
}

// --- Shared Interactive Picker Helpers ---

static int pickStaffIndex(const Company& company, const ConsoleUI& ui,
                          const char* title, int managersOnly) {
    int total = company.getEmployeeCount();
    if (total <= 0) {
        ui.drawBanner(title, company.getCompanyName());
        ui.showMessage(6, "No staff members in the company yet.", 1);
        ui.waitForEsc();
        return -1;
    }

    int* indexMap = new int[total];
    int matchCount = 0;
    for (int i = 0; i < total; ++i) {
        const Employee* emp = company.getEmployeeAt(i);
        if (managersOnly == 0 || emp->isManager() != 0) {
            indexMap[matchCount] = i;
            ++matchCount;
        }
    }

    if (matchCount == 0) {
        delete[] indexMap;
        ui.drawBanner(title, company.getCompanyName());
        ui.showMessage(6, "No Managers found in the company yet.", 1);
        ui.waitForEsc();
        return -1;
    }

    char (*labelsBuf)[96] = new char[matchCount][96];
    const char** labels = new const char*[matchCount];
    for (int i = 0; i < matchCount; ++i) {
        const Employee* emp = company.getEmployeeAt(indexMap[i]);
        const char* tag = (emp->isManager() != 0) ? "MGR" : "EMP";
        snprintf(labelsBuf[i], 96, "[%s ID:%d] %-18s | Sal:%d | Proj:%d",
                 tag, emp->getID(), emp->getName(),
                 emp->getSalary(), emp->get_num_of_projects());
        labels[i] = labelsBuf[i];
    }

    int picked = ui.showMenu(title, "Use Up/Down + Enter to choose (ESC to cancel)", labels, matchCount);
    int actualIndex = (picked >= 0) ? indexMap[picked] : -1;

    delete[] labels;
    delete[] labelsBuf;
    delete[] indexMap;
    return actualIndex;
}

static int pickProjectIndex(const Company& company, const ConsoleUI& ui, const char* title) {
    int n = company.getProjectCount();
    if (n <= 0) {
        ui.drawBanner(title, company.getCompanyName());
        ui.showMessage(6, "No projects in the company catalog yet.", 1);
        ui.waitForEsc();
        return -1;
    }

    char (*labelsBuf)[96] = new char[n][96];
    const char** labels = new const char*[n];
    for (int i = 0; i < n; ++i) {
        const Project* p = company.getProjectAt(i);
        const Manager* mgr = (p->getManagerID() >= 0) ? company.getManagerByID(p->getManagerID()) : nullptr;
        const char* mgrName = (mgr != nullptr) ? mgr->getName() : "Unassigned";
        snprintf(labelsBuf[i], 96, "[P#%d] %-16s | Mgr: %-12s | Team: %d",
                 p->getID(), p->getName(), mgrName, p->getMemberCount());
        labels[i] = labelsBuf[i];
    }

    int choice = ui.showMenu(title, "Use Up/Down + Enter to choose (ESC to cancel)", labels, n);
    delete[] labels;
    delete[] labelsBuf;
    return choice;
}

// --- Screen 1: Add Staff (Employee or Manager) ---

static void screenAddStaff(Company& company, const ConsoleUI& ui) {
    const char* roleOpts[] = {
        "Add Regular Employee (reports to a Manager)",
        "Add Manager (leads a Department, Team & Projects)"
    };
    int roleChoice = ui.showMenu("ADD STAFF MEMBER", company.getCompanyName(), roleOpts, 2);
    if (roleChoice < 0) return;

    ui.drawBanner(roleChoice == 1 ? "ADD NEW MANAGER" : "ADD NEW EMPLOYEE", company.getCompanyName());

    int id = 0;
    char nameBuf[100];
    int salary = 0;
    char deptBuf[80];

    ui.gotoxy(4, 5); cout << "Staff ID          :";
    ui.gotoxy(4, 6); cout << "Full Name         :";
    ui.gotoxy(4, 7); cout << "Salary            :";
    if (roleChoice == 1) {
        ui.gotoxy(4, 8); cout << "Department        :";
    }

    if (ui.readInt(25, 5, 10, &id, 0, 0, 10) == 0) {
        ui.showMessage(12, "Cancelled.", 1);
        ui.waitForKey();
        return;
    }
    if (company.findIndexByID(id) != -1) {
        ui.showMessage(12, "Error: A staff member with this ID already exists!", 1);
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

    if (roleChoice == 1) {
        if (ui.readLine(25, 8, 30, deptBuf, static_cast<int>(sizeof(deptBuf)), "General", 0, 10) == 0) {
            ui.showMessage(12, "Cancelled.", 1);
            ui.waitForKey();
            return;
        }
        Manager mgr(id, nameBuf, salary, deptBuf);
        if (company.addManager(mgr) != 0) {
            ui.showMessage(12, "Manager added successfully!", 0);
        } else {
            ui.showMessage(12, "Failed to add manager.", 1);
        }
        ui.waitForKey();
        return;
    }

    Employee emp(id, nameBuf, salary);
    if (company.addEmployee(emp) == 0) {
        ui.showMessage(12, "Failed to add employee.", 1);
        ui.waitForKey();
        return;
    }

    if (company.getManagerCount() > 0) {
        const char* assignOpts[] = { "Assign to a Manager now", "Leave unassigned for now" };
        if (ui.showMenu("SUPERVISING MANAGER", "Choose whether this employee works under a Manager", assignOpts, 2) == 0) {
            int mgrIdx = pickStaffIndex(company, ui, "SELECT SUPERVISING MANAGER", 1);
            if (mgrIdx >= 0) {
                company.assignEmployeeToManager(id, company.getEmployeeAt(mgrIdx)->getID());
            }
        }
    }

    ui.drawBanner("ADD NEW EMPLOYEE", company.getCompanyName());
    ui.showMessage(6, "Employee added successfully!", 0);
    ui.waitForKey();
}

// --- Screen 2: Display Staff Details & Hierarchy ---

static void printFullHierarchyCard(const Company& company, const Employee* emp) {
    print_employee(*emp);

    if (emp->getManagerID() >= 0) {
        int supIdx = company.findIndexByID(emp->getManagerID());
        if (supIdx != -1) {
            cout << "\n  Reports To: [ID: " << emp->getManagerID() << "] "
                 << company.getEmployeeAt(supIdx)->getName() << endl;
        }
    }

    if (emp->isManager() != 0) {
        const Manager* mgr = static_cast<const Manager*>(emp);

        cout << "\n  Responsible For Projects (" << mgr->getManagedProjectCount() << "):" << endl;
        if (mgr->getManagedProjectCount() == 0) {
            cout << "   (none)" << endl;
        } else {
            for (int i = 0; i < mgr->getManagedProjectCount(); ++i) {
                int pIdx = company.findProjectIndexByID(mgr->getManagedProjectID(i));
                if (pIdx != -1) {
                    cout << "   * ";
                    company.getProjectAt(pIdx)->print();
                    cout << endl;
                }
            }
        }

        cout << "\n  Direct Reports Working Under Manager (" << mgr->getTeamCount() << "):" << endl;
        if (mgr->getTeamCount() == 0) {
            cout << "   (none)" << endl;
        } else {
            for (int i = 0; i < mgr->getTeamCount(); ++i) {
                int subIdx = company.findIndexByID(mgr->getTeamMemberID(i));
                if (subIdx != -1) {
                    const Employee* sub = company.getEmployeeAt(subIdx);
                    cout << "   * [ID: " << sub->getID() << "] " << sub->getName()
                         << " (Salary: " << sub->getSalary()
                         << ", Projects: " << sub->get_num_of_projects() << ")" << endl;
                }
            }
        }
    }
}

static void screenDisplayAll(const Company& company, const ConsoleUI& ui) {
    while (1) {
        int idx = pickStaffIndex(company, ui, "ALL COMPANY STAFF & HIERARCHY", 0);
        if (idx < 0) break;

        ui.drawBanner("STAFF DETAILS & HIERARCHY", company.getCompanyName());
        ui.gotoxy(0, 5);
        printFullHierarchyCard(company, company.getEmployeeAt(idx));
        ui.waitForEsc("Press ESC to return to staff list...");
    }
}

// --- Screen 3: Manage Company Projects ---

static void screenViewProjectDetails(const Company& company, const ConsoleUI& ui) {
    while (1) {
        int pIdx = pickProjectIndex(company, ui, "COMPANY PROJECT CATALOG");
        if (pIdx < 0) break;

        const Project* p = company.getProjectAt(pIdx);
        ui.drawBanner("PROJECT DETAILS & TEAM", company.getCompanyName());
        ui.gotoxy(2, 5);
        p->print();

        ui.gotoxy(2, 7);
        if (p->getManagerID() >= 0) {
            const Manager* mgr = company.getManagerByID(p->getManagerID());
            cout << "Responsible Manager: " << (mgr ? mgr->getName() : "Unknown")
                 << " (ID: " << p->getManagerID() << ", Dept: "
                 << (mgr ? mgr->getDepartment() : "-") << ")";
        } else {
            cout << "Responsible Manager: Unassigned";
        }

        ui.gotoxy(2, 9);
        cout << "Assigned Team Members (" << p->getMemberCount() << "):";
        for (int i = 0; i < p->getMemberCount(); ++i) {
            int eIdx = company.findIndexByID(p->getMemberID(i));
            ui.gotoxy(4, 10 + i);
            if (eIdx != -1) {
                const Employee* emp = company.getEmployeeAt(eIdx);
                cout << "- [" << emp->getRole() << " ID:" << emp->getID() << "] " << emp->getName();
            }
        }
        ui.waitForEsc("Press ESC to return to project list...");
    }
}

static void screenManageProjects(Company& company, const ConsoleUI& ui) {
    const char* menu[] = {
        "View All Projects & Assigned Teams",
        "Create New Company Project",
        "Assign Responsible Manager to Project",
        "Assign Employee to Project",
        "Remove Employee from Project",
        "Update Project Info & Budget",
        "Delete Project from Company"
    };

    while (1) {
        char sub[96];
        snprintf(sub, sizeof(sub), "%s | Catalog Projects: %d | Total Assignments: %d",
                 company.getCompanyName(), company.getProjectCount(), company.getTotalProjects());
        int choice = ui.showMenu("COMPANY PROJECT MANAGEMENT", sub, menu, 7);
        if (choice < 0) break;

        if (choice == 0) {
            screenViewProjectDetails(company, ui);
        } else if (choice == 1) {
            ui.drawBanner("CREATE NEW PROJECT", company.getCompanyName());
            int pid = 0;
            int budget = 0;
            char pname[100];
            char ploc[100];

            ui.gotoxy(4, 5); cout << "Project ID        :";
            ui.gotoxy(4, 6); cout << "Project Name      :";
            ui.gotoxy(4, 7); cout << "Project Location  :";
            ui.gotoxy(4, 8); cout << "Project Budget    :";

            if (ui.readInt(25, 5, 10, &pid, 0, 0, 10) == 0) continue;
            if (company.findProjectIndexByID(pid) != -1) {
                ui.showMessage(12, "Error: Project ID already exists!", 1);
                ui.waitForKey();
                continue;
            }
            if (ui.readLine(25, 6, 30, pname, static_cast<int>(sizeof(pname)), nullptr, 0, 10) == 0 ||
                pname[0] == '\0') continue;
            if (ui.readLine(25, 7, 30, ploc, static_cast<int>(sizeof(ploc)), nullptr, 0, 10) == 0) continue;
            if (ui.readInt(25, 8, 12, &budget, 1, 0, 10) == 0) continue;

            company.addProject(Project(pid, pname, ploc, budget));
            if (company.getManagerCount() > 0) {
                const char* q[] = { "Assign a Manager now", "Leave unassigned" };
                if (ui.showMenu("ASSIGN PROJECT MANAGER", pname, q, 2) == 0) {
                    int mIdx = pickStaffIndex(company, ui, "PICK RESPONSIBLE MANAGER", 1);
                    if (mIdx >= 0) {
                        company.assignProjectManager(pid, company.getEmployeeAt(mIdx)->getID());
                    }
                }
            }
            ui.drawBanner("CREATE NEW PROJECT", company.getCompanyName());
            ui.showMessage(6, "Project created in Company catalog!", 0);
            ui.waitForKey();
        } else if (choice == 2) {
            int pIdx = pickProjectIndex(company, ui, "SELECT PROJECT FOR MANAGER");
            if (pIdx < 0) continue;
            int mIdx = pickStaffIndex(company, ui, "SELECT RESPONSIBLE MANAGER", 1);
            if (mIdx < 0) continue;

            int pid = company.getProjectAt(pIdx)->getID();
            int mid = company.getEmployeeAt(mIdx)->getID();
            ui.drawBanner("ASSIGN PROJECT MANAGER", company.getCompanyName());
            if (company.assignProjectManager(pid, mid) != 0) {
                ui.showMessage(6, "Manager assigned to project!", 0);
            } else {
                ui.showMessage(6, "Failed to assign manager.", 1);
            }
            ui.waitForKey();
        } else if (choice == 3) {
            int pIdx = pickProjectIndex(company, ui, "SELECT PROJECT TO ASSIGN");
            if (pIdx < 0) continue;
            int eIdx = pickStaffIndex(company, ui, "SELECT STAFF MEMBER TO ADD", 0);
            if (eIdx < 0) continue;

            int pid = company.getProjectAt(pIdx)->getID();
            int eid = company.getEmployeeAt(eIdx)->getID();
            ui.drawBanner("ASSIGN TO PROJECT", company.getCompanyName());
            if (company.assignProjectToEmployee(pid, eid) != 0) {
                ui.showMessage(6, "Staff member assigned to project!", 0);
            } else {
                ui.showMessage(6, "Failed to assign staff member.", 1);
            }
            ui.waitForKey();
        } else if (choice == 4) {
            int pIdx = pickProjectIndex(company, ui, "SELECT PROJECT");
            if (pIdx < 0) continue;
            int eIdx = pickStaffIndex(company, ui, "SELECT STAFF TO REMOVE FROM PROJECT", 0);
            if (eIdx < 0) continue;

            int pid = company.getProjectAt(pIdx)->getID();
            int eid = company.getEmployeeAt(eIdx)->getID();
            ui.drawBanner("REMOVE FROM PROJECT", company.getCompanyName());
            if (company.removeEmployeeFromProject(pid, eid) != 0) {
                ui.showMessage(6, "Removed from project!", 0);
            } else {
                ui.showMessage(6, "That staff member was not on this project.", 1);
            }
            ui.waitForKey();
        } else if (choice == 5) {
            int pIdx = pickProjectIndex(company, ui, "SELECT PROJECT TO UPDATE");
            if (pIdx < 0) continue;
            const Project* p = company.getProjectAt(pIdx);
            int pid = p->getID();
            char pname[100];
            char ploc[100];
            int budget = p->getBudget();

            ui.drawBanner("UPDATE PROJECT", p->getName());
            ui.gotoxy(4, 5); cout << "Project Name      :";
            ui.gotoxy(4, 6); cout << "Project Location  :";
            ui.gotoxy(4, 7); cout << "Project Budget    :";
            if (ui.readLine(25, 5, 30, pname, static_cast<int>(sizeof(pname)), p->getName(), 0, 9) != 0 &&
                ui.readLine(25, 6, 30, ploc, static_cast<int>(sizeof(ploc)), p->getLocation(), 0, 9) != 0 &&
                ui.readInt(25, 7, 12, &budget, 1, p->getBudget(), 9) != 0) {
                company.updateProject(pid, pname, ploc, budget);
                ui.showMessage(11, "Project updated and synced across all staff!", 0);
                ui.waitForKey();
            }
        } else if (choice == 6) {
            int pIdx = pickProjectIndex(company, ui, "DELETE COMPANY PROJECT");
            if (pIdx < 0) continue;
            int pid = company.getProjectAt(pIdx)->getID();
            const char* confirm[] = { "No, keep project", "Yes, delete project" };
            if (ui.showMenu("CONFIRM PROJECT DELETION", company.getProjectAt(pIdx)->getName(), confirm, 2) == 1) {
                ui.drawBanner("DELETE PROJECT", company.getCompanyName());
                if (company.removeProjectByID(pid) != 0) {
                    ui.showMessage(6, "Project deleted and detached from manager & staff.", 0);
                } else {
                    ui.showMessage(6, "Failed to delete project.", 1);
                }
                ui.waitForKey();
            }
        }
    }
}

// --- Screen 4: Manage Teams (Managers & Subordinates) ---

static void screenManageTeams(Company& company, const ConsoleUI& ui) {
    const char* opts[] = {
        "View Manager's Team & Managed Projects",
        "Assign Employee Under a Manager",
        "Unassign Employee from Manager"
    };

    while (1) {
        int choice = ui.showMenu("TEAM & MANAGER HIERARCHY", company.getCompanyName(), opts, 3);
        if (choice < 0) break;

        if (choice == 0) {
            int mIdx = pickStaffIndex(company, ui, "SELECT MANAGER TO VIEW", 1);
            if (mIdx < 0) continue;
            ui.drawBanner("MANAGER TEAM & PROJECTS", company.getCompanyName());
            ui.gotoxy(0, 5);
            printFullHierarchyCard(company, company.getEmployeeAt(mIdx));
            ui.waitForEsc();
        } else if (choice == 1) {
            int eIdx = pickStaffIndex(company, ui, "SELECT STAFF MEMBER TO ASSIGN", 0);
            if (eIdx < 0) continue;
            int mIdx = pickStaffIndex(company, ui, "SELECT SUPERVISING MANAGER", 1);
            if (mIdx < 0) continue;

            int eid = company.getEmployeeAt(eIdx)->getID();
            int mid = company.getEmployeeAt(mIdx)->getID();
            ui.drawBanner("ASSIGN TO MANAGER", company.getCompanyName());
            if (company.assignEmployeeToManager(eid, mid) != 0) {
                ui.showMessage(6, "Employee assigned under Manager!", 0);
            } else {
                ui.showMessage(6, "Cannot assign (e.g., cannot report to self).", 1);
            }
            ui.waitForKey();
        } else if (choice == 2) {
            int eIdx = pickStaffIndex(company, ui, "SELECT STAFF MEMBER TO UNASSIGN", 0);
            if (eIdx < 0) continue;
            int eid = company.getEmployeeAt(eIdx)->getID();
            ui.drawBanner("UNASSIGN FROM MANAGER", company.getCompanyName());
            company.unassignEmployeeFromManager(eid);
            ui.showMessage(6, "Manager link cleared.", 0);
            ui.waitForKey();
        }
    }
}

// --- Screen 5: Search Staff ---

static void screenSearchStaff(const Company& company, const ConsoleUI& ui) {
    const char* options[] = { "Search by Staff ID", "Search by Name (partial)" };
    int mode = ui.showMenu("SEARCH STAFF", company.getCompanyName(), options, 2);
    if (mode < 0) return;

    ui.drawBanner("SEARCH RESULTS", company.getCompanyName());
    if (mode == 0) {
        int id = 0;
        ui.gotoxy(4, 5); cout << "Enter Staff ID    :";
        if (ui.readInt(25, 5, 10, &id, 0, 0, 7) == 0) return;

        int idx = company.findIndexByID(id);
        if (idx == -1) {
            ui.showMessage(9, "No staff member found with that ID.", 1);
        } else {
            ui.gotoxy(0, 9);
            printFullHierarchyCard(company, company.getEmployeeAt(idx));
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
            ui.showMessage(9, "No matching staff members found.", 1);
        }
    }
    ui.waitForEsc();
}

// --- Screen 6: Modify Staff ---

static void screenModifyStaff(Company& company, const ConsoleUI& ui) {
    int idx = pickStaffIndex(company, ui, "MODIFY STAFF MEMBER", 0);
    if (idx < 0) return;

    int empId = company.getEmployeeAt(idx)->getID();
    const char* actions[] = {
        "Edit Name & Salary",
        "Give Salary Bonus (+ operator)",
        "Increment Salary (++ operator)",
        "Add Prefix / Suffix to Name (+ operator)",
        "Edit Department (Managers only)"
    };

    while (1) {
        const Employee* emp = company.getEmployeeAt(company.findIndexByID(empId));
        if (emp == nullptr) break;

        char sub[96];
        snprintf(sub, sizeof(sub), "[%s ID:%d] %s | Salary: %d | Projects: %d",
                 emp->getRole(), emp->getID(), emp->getName(),
                 emp->getSalary(), emp->get_num_of_projects());
        int act = ui.showMenu("MODIFY STAFF MEMBER", sub, actions, 5);
        if (act < 0) break;

        ui.drawBanner("MODIFY STAFF MEMBER", sub);
        if (act == 0) {
            char nameBuf[100];
            int sal = emp->getSalary();
            ui.gotoxy(4, 5); cout << "New Name          :";
            ui.gotoxy(4, 6); cout << "New Salary        :";
            if (ui.readLine(25, 5, 30, nameBuf, static_cast<int>(sizeof(nameBuf)), emp->getName(), 0, 8) != 0 &&
                ui.readInt(25, 6, 10, &sal, 1, emp->getSalary(), 8) != 0) {
                company.updateEmployee(empId, nameBuf, sal);
                ui.showMessage(10, "Staff member updated!", 0);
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
            const Manager* mgr = company.getManagerByID(empId);
            if (mgr == nullptr) {
                ui.showMessage(6, "Only Managers have a department.", 1);
            } else {
                char deptBuf[80];
                ui.gotoxy(4, 5); cout << "New Department    :";
                if (ui.readLine(25, 5, 30, deptBuf, static_cast<int>(sizeof(deptBuf)), mgr->getDepartment(), 0, 7) != 0) {
                    company.updateManagerDepartment(empId, deptBuf);
                    ui.showMessage(9, "Department updated!", 0);
                }
            }
        }
        ui.waitForKey();
    }
}

// --- Screen 7: Remove Staff Member ---

static void screenRemoveStaff(Company& company, const ConsoleUI& ui) {
    int idx = pickStaffIndex(company, ui, "REMOVE STAFF MEMBER", 0);
    if (idx < 0) return;

    const Employee* emp = company.getEmployeeAt(idx);
    int empId = emp->getID();
    char prompt[96];
    snprintf(prompt, sizeof(prompt), "Delete [%s ID:%d] %s?", emp->getRole(), empId, emp->getName());

    const char* confirm[] = { "No, keep staff member", "Yes, remove staff member" };
    if (ui.showMenu("CONFIRM REMOVAL", prompt, confirm, 2) == 1) {
        ui.drawBanner("REMOVE STAFF MEMBER", company.getCompanyName());
        if (company.removeEmployeeByID(empId) != 0) {
            ui.showMessage(6, "Removed and cleaned up all project/team references.", 0);
        } else {
            ui.showMessage(6, "Failed to remove staff member.", 1);
        }
        ui.waitForKey();
    }
}

// --- Screen 8: Analytics, Compare & Unit Tests ---

static void screenAnalyticsAndTests(const Company& company, const ConsoleUI& ui) {
    const char* menu[] = {
        "Company Summary & Top Performer",
        "Compare Two Staff (>, <, ==, +)",
        "Run Automated Unit Tests"
    };

    while (1) {
        int ch = ui.showMenu("ANALYTICS, COMPARE & TESTS", company.getCompanyName(), menu, 3);
        if (ch < 0) break;

        if (ch == 0) {
            ui.drawBanner("COMPANY ANALYTICS", company.getCompanyName());
            ui.gotoxy(4, 5); cout << "Total Staff       : " << company.getEmployeeCount()
                                   << " (Managers: " << company.getManagerCount() << ")";
            ui.gotoxy(4, 6); cout << "Total Payroll     : " << company.getTotalPayroll();
            ui.gotoxy(4, 7); cout << "Catalog Projects  : " << company.getProjectCount()
                                   << " (Staff Assignments: " << company.getTotalProjects() << ")";

            int topIdx = company.getTopPerformerIndex();
            ui.drawDivider(9);
            if (topIdx != -1) {
                ui.gotoxy(4, 10);
                ui.setColor(ConsoleUI::CLR_HEADER);
                cout << "Top Performer (via Employee operator>):";
                ui.resetColor();
                ui.gotoxy(0, 11);
                print_employee(*company.getEmployeeAt(topIdx));
            } else {
                ui.showMessage(10, "No staff available for analytics.", 1);
            }
            ui.waitForEsc();
        } else if (ch == 1) {
            if (company.getEmployeeCount() < 2) {
                ui.drawBanner("STAFF COMPARISON", company.getCompanyName());
                ui.showMessage(6, "Need at least 2 staff members to compare.", 1);
                ui.waitForEsc();
                continue;
            }
            int i1 = pickStaffIndex(company, ui, "PICK FIRST STAFF MEMBER", 0);
            int i2 = (i1 >= 0) ? pickStaffIndex(company, ui, "PICK SECOND STAFF MEMBER", 0) : -1;
            if (i1 >= 0 && i2 >= 0) {
                const Employee* a = company.getEmployeeAt(i1);
                const Employee* b = company.getEmployeeAt(i2);
                char* joined = (*a) + (*b);

                ui.drawBanner("COMPARISON RESULT", company.getCompanyName());
                ui.gotoxy(4, 5); cout << a->getName() << " vs " << b->getName();
                ui.gotoxy(4, 7);
                if ((*a == *b) != 0) {
                    cout << "Result: Records have equal ID, name, salary & projects (==).";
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
        } else if (ch == 2) {
            ui.drawBanner("AUTOMATED UNIT TESTS", "Verifying Project, Employee, Manager & Company");
            ui.gotoxy(0, 5);
            run_all_tests();
            ui.waitForEsc();
        }
    }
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
        "Add Staff (Employee / Manager)",
        "Display All Staff & Hierarchy",
        "Manage Projects (Company Catalog)",
        "Manage Teams (Managers & Subordinates)",
        "Search Staff (ID / Name)",
        "Modify Staff (Info / Bonus / Dept)",
        "Remove Staff Member",
        "Analytics, Compare & Unit Tests",
        "Exit"
    };

    while (1) {
        char subtitle[96];
        snprintf(subtitle, sizeof(subtitle), "%s | Staff:%d (Mgr:%d) | Projects:%d | Payroll:%d",
                 company.getCompanyName(), company.getEmployeeCount(),
                 company.getManagerCount(), company.getProjectCount(),
                 company.getTotalPayroll());

        int choice = ui.showMenu("COMPANY HR MANAGEMENT SYSTEM", subtitle, menuItems, 9);
        if (choice == -1 || choice == 8) {
            ui.drawBanner("GOODBYE", company.getCompanyName());
            ui.showMessage(5, "Exiting Company HR Management System.", 0);
            ui.gotoxy(0, 8);
            break;
        }

        switch (choice) {
            case 0: screenAddStaff(company, ui); break;
            case 1: screenDisplayAll(company, ui); break;
            case 2: screenManageProjects(company, ui); break;
            case 3: screenManageTeams(company, ui); break;
            case 4: screenSearchStaff(company, ui); break;
            case 5: screenModifyStaff(company, ui); break;
            case 6: screenRemoveStaff(company, ui); break;
            case 7: screenAnalyticsAndTests(company, ui); break;
            default: break;
        }
    }

    return 0;
}
