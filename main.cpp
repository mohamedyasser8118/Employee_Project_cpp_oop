#include <iostream>
#include <cstring>
#include <cctype>
#include <cassert>
#include <cstdio>
#include "Project.h"
#include "Department.h"
#include "Employee.h"
#include "Manager.h"
#include "StaffRoles.h"
#include "Company.h"
#include "ConsoleUI.h"

using namespace std;

static int eq_ci(const char* a, const char* b) {
    if (a == nullptr || b == nullptr) return 0;
    while (*a != '\0' && *b != '\0') {
        if (tolower(static_cast<unsigned char>(*a)) !=
            tolower(static_cast<unsigned char>(*b))) {
            return 0;
        }
        ++a;
        ++b;
    }
    return (*a == '\0' && *b == '\0') ? 1 : 0;
}

/**
 * @brief Runs all automated <cassert> tests for Employee, Project, Manager,
 *        StaffRoles, Department, and Company (Sections 1-13).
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

    // 3. Employee setters
    Employee e3;
    e3.setID(3);
    e3.setName("Ali");
    e3.setSalary(5000);
    cout << "\n=== 3. Employee Setters ===" << endl;
    print_employee(e3);
    assert(e3.getID() == 3);
    assert(strcmp(e3.getName(), "Ali") == 0);
    assert(e3.getSalary() == 5000);

    // 4. Project management on Employee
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

    // 5. Rule of Three & Equality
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

    // 6. Conversion operators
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
    assert(strcmp(combined_names, "mo Ali") == 0);
    delete[] combined_names;
    assert(strcmp(e_suffix.getName(), "mo Yasser") == 0);
    assert(strcmp(e_prefix.getName(), "Eng. mo") == 0);
    assert(e_bonus_right.getSalary() == 1500);
    assert(e_bonus_left.getSalary() == 1500);
    cout << "All + overloads passed." << endl;

    // 8. Increment operators
    Employee e_inc(10, "Sara", 7500);
    Employee prev = e_inc++;
    assert(prev.getSalary() == 7500);
    assert(e_inc.getSalary() == 7501);
    Employee& ref = ++e_inc;
    assert(e_inc.getSalary() == 7502);
    assert(&ref == &e_inc);
    cout << "\n=== 8. Increment Operators (++e / e++) ===" << endl;
    cout << "After postfix & prefix ++, Sara salary: " << e_inc.getSalary() << endl;

    // 9. Comparison operators
    cout << "\n=== 9. Comparison Operators (>, <, >=, <=, !=) ===" << endl;
    assert((e3 > e1) == 1);
    assert((e1 < e3) == 1);
    assert((e3 >= e1) == 1);
    assert((e1 <= e3) == 1);
    assert((e1 != e3) == 1);

    Employee e_more_proj(20, "Omar", 5000);
    e_more_proj.add_project(301, "AI Module", "Cairo");
    e_more_proj.add_project(302, "Cloud Sync", "Giza");
    assert((e_more_proj > e3) == 1);
    assert((e3 < e_more_proj) == 1);
    cout << "Comparison & tie-breaker checks passed." << endl;

    // 10. Non-member helper: total_salaries
    int salaries[] = { e1.getSalary(), e3.getSalary(), e_inc.getSalary() };
    int total = total_salaries(salaries, 3);
    cout << "\n=== 10. Helper Functions (total_salaries) ===" << endl;
    assert(total == 1000 + 5000 + 7502);
    assert(total_salaries(nullptr, 3) == 0);
    assert(total_salaries(salaries, 0) == 0);
    cout << "Total salaries: " << total << endl;

    // 11. Company manager tests
    cout << "\n=== 11. Company Manager Tests ===" << endl;
    Company comp("TestCorp");
    assert(strcmp(comp.getCompanyName(), "TestCorp") == 0);
    assert(comp.getEmployeeCount() == 0);
    assert(comp.getTopPerformerIndex() == -1);
    assert(comp.addEmployee(e1) == 1);
    assert(comp.addEmployee(e1) == 0);
    assert(comp.addEmployee(e3) == 1);
    assert(comp.addEmployee(e_more_proj) == 1);
    assert(comp.addEmployee(e_inc) == 1);
    assert(comp.addEmployee(Employee(50, "Nadia", 4200)) == 1);
    assert(comp.getEmployeeCount() == 5);
    assert(comp.findIndexByID(3) == 1);
    assert(comp.findIndexByName("omar") == 2);
    assert(comp.updateEmployee(50, "Nadia Adel", 4500) == 1);
    assert(comp.giveBonus(3, 250) == 1);
    assert(comp.incrementSalary(3) == 1);
    assert(comp.addNamePrefix(50, "Dr. ") == 1);
    assert(comp.addNameSuffix(50, " PhD") == 1);
    assert(strcmp(comp.getEmployeeAt(4)->getName(), "Dr. Nadia Adel PhD") == 0);
    assert(comp.addProjectToEmployee(3, 401, "API Core", "Cairo") == 1);
    assert(comp.updateEmployeeProject(3, 0, 402, "API v2", "Alex") == 1);
    assert(comp.getTotalPayroll() == 1000 + 5251 + 5000 + 7502 + 4500);
    assert(comp.getTotalProjects() == 3 + 1 + 2);
    assert(comp.getTopPerformerIndex() == 3);

    Company comp_copy(comp);
    Company comp_assign;
    comp_assign = comp;
    comp_assign = comp_assign;
    assert(comp_copy.removeEmployeeByID(50) == 1);
    assert(comp_copy.getEmployeeCount() == 4);
    assert(comp.getEmployeeCount() == 5);
    assert(comp_assign.getEmployeeCount() == 5);
    cout << "Company CRUD, analytics, resize, and Rule of Three passed." << endl;

    // 12. Stage 4: Project, Manager & Hierarchy tests
    cout << "\n=== 12. Stage 4: Project, Manager & Hierarchy Tests ===" << endl;
    Project p1(10, "Core ERP", "Cairo", 80000);
    p1.setManagerID(500);
    assert(p1.addMember(1) == 1);
    assert(p1.addMember(1) == 0);
    assert(p1.addMember(2) == 1);
    Project p_copy(p1);
    assert(p_copy == p1);
    assert(p_copy.removeMember(1) == 1);
    assert(p1.getMemberCount() == 2);
    p_copy.setBudget(95000);
    assert((p_copy != p1) == 1);

    Manager m1(500, "Karim", 25000, "Engineering");
    assert(strcmp(m1.getRole(), "Manager") == 0);
    assert(m1.isManager() == 1);
    assert(m1.isProjectManager() == 0);
    assert(m1.addTeamMember(1) == 1);
    assert(m1.addTeamMember(500) == 0);
    Employee* polyPtr = m1.clone();
    assert(polyPtr->isManager() == 1);
    delete polyPtr;

    Company org("Stage4 Corp");
    assert(org.addManager(Manager(100, "Boss One", 30000, "Backend")) == 1);
    assert(org.addManager(Manager(101, "Boss Two", 28000, "Frontend")) == 1);
    assert(org.addEmployee(Employee(200, "Dev A", 12000)) == 1);
    assert(org.addEmployee(Employee(201, "Dev B", 13000)) == 1);
    assert(org.assignEmployeeToManager(200, 201) == 0);
    assert(org.assignEmployeeToManager(100, 100) == 0);
    assert(org.assignEmployeeToManager(200, 100) == 1);
    assert(org.assignEmployeeToManager(201, 101) == 1);
    assert(org.addProject(Project(1, "Billing API", "Cairo", 50000)) == 1);
    assert(org.assignProjectManager(1, 101) == 1);
    assert(org.assignProjectToEmployee(1, 200) == 1);
    assert(org.updateProject(1, "Billing API v2", "Alexandria", 75000) == 1);
    assert(org.removeEmployeeByID(101) == 1);
    assert(org.getEmployeeAt(org.findIndexByID(201))->getManagerID() == -1);
    assert(org.getProjectAt(0)->getManagerID() == -1);
    assert(org.removeProjectByID(1) == 1);
    cout << "Project, Manager inheritance, hierarchy & integrity checks passed." << endl;

    // 13. Stage 5: Specialized Roles, Department Partitions, Mandatory PM & Distribution
    cout << "\n=== 13. Stage 5: Roles, Departments, Mandatory PM & Distribution ===" << endl;

    // 13a. Polymorphic roles & compensation formulas
    Engineer eng(301, "Tarek", 14000, "Embedded", 10, 100);
    Salesperson sls(302, "Heba", 10000, 200000, 5);
    HRSpecialist hrs(303, "Dina", 11000, "Talent", 4, 500);
    ProjectManager pm(304, "Rami", 22000, "PMO", 3000, "Scrum", 1);

    assert(strcmp(eng.getRole(), "Engineer") == 0);
    assert(eng.calculateCompensation() == 15000);
    assert(strcmp(sls.getRole(), "Salesperson") == 0);
    assert(sls.calculateCompensation() == 20000);
    assert(strcmp(hrs.getRole(), "HRSpecialist") == 0);
    assert(hrs.calculateCompensation() == 13000);
    assert(strcmp(pm.getRole(), "ProjectManager") == 0);
    assert(pm.isManager() == 1);
    assert(pm.isProjectManager() == 1);
    assert(pm.calculateCompensation() == 22000 + 3000 + 1500);

    // Role copy / assignment Rule of Three checks
    Engineer engCopy(eng);
    assert(strcmp(engCopy.getSpecialization(), "Embedded") == 0);
    engCopy.setSpecialization("AI");
    assert(strcmp(eng.getSpecialization(), "Embedded") == 0);

    ProjectManager pmCopy;
    pmCopy = pm;
    assert(strcmp(pmCopy.getMethodology(), "Scrum") == 0);
    assert(pmCopy.isPMPCertified() == 1);
    assert(pmCopy.calculateCompensation() == 26500);

    // 13b. Department Rule of Three & member management
    Department d1(1, "Engineering", "Engineer");
    d1.setManagerID(101);
    assert(d1.addMember(301) == 1);
    assert(d1.addMember(301) == 0);
    Department dCopy(d1);
    assert(dCopy == d1);
    assert(dCopy.removeMember(301) == 1);
    assert(d1.getMemberCount() == 1);

    // 13c. Company partitions, auto-partitioning, mandatory PM, and distribution analytics
    Company corp("Stage5 Real Corp");
    corp.seedSampleData();

    assert(corp.getDepartmentCount() == 4);
    assert(corp.getProjectManagerCount() == 2);
    assert(corp.getStaffCountByRole("Engineer") == 2);
    assert(corp.getStaffCountByRole("Salesperson") == 2);
    assert(corp.getStaffCountByRole("HRSpecialist") == 1);
    assert(corp.getStaffCountByRole("ProjectManager") == 2);
    assert(corp.getStaffCountByRole("Manager") == 3);

    // Mandatory PM rule: non-PM Manager (101) and Engineer (201) MUST be rejected!
    assert(corp.createProjectWithPM(99, "Bad Proj", "Cairo", "Software", 10000, 101) == 0);
    assert(corp.createProjectWithPM(99, "Bad Proj", "Cairo", "Software", 10000, 201) == 0);
    // Valid PM (104) succeeds
    assert(corp.createProjectWithPM(99, "Good Proj", "Cairo", "Software", 25000, 104) == 1);
    assert(corp.assignProjectPM(99, 101) == 0); // Reassign to non-PM rejected
    assert(corp.assignProjectPM(99, 105) == 1); // Reassign to PM 105 succeeds
    assert(corp.getProjectManagerByID(104)->hasManagedProject(99) == 0);
    assert(corp.getProjectManagerByID(105)->hasManagedProject(99) == 1);

    // Distribution by location and category
    assert(corp.getProjectCountByLocation("Cairo") == 3); // Payroll Engine, Enterprise CRM, Good Proj
    assert(corp.getProjectCountByLocation("Giza") == 1);
    assert(corp.getProjectCountByLocation("Alexandria") == 1);
    assert(corp.getProjectCountByCategory("Software") == 2);
    assert(corp.getProjectCountByCategory("Data & AI") == 1);
    assert(corp.getBudgetByLocation("Cairo") == 50000 + 45000 + 25000);
    assert(corp.getBudgetByCategory("Infrastructure") == 120000);

    // Auto-partitioning new Engineer into Engineering Department (Dept 1 -> Manager 101)
    assert(corp.addStaffToPartition(Engineer(299, "Ziad", 14000, "Security", 5, 200)) == 1);
    assert(corp.getEmployeeAt(corp.findIndexByID(299))->getDepartmentID() == 1);
    assert(corp.getEmployeeAt(corp.findIndexByID(299))->getManagerID() == 101);
    assert(corp.getDepartmentAt(0)->hasMember(299) == 1);

    // Department payroll includes members + dept manager without double counting
    int engDeptPayroll = corp.getDepartmentPayroll(1);
    assert(engDeptPayroll == (15000 + 1500) + (16000 + 1600) + (14000 + 1000) + (22000 + 3000));

    // Total compensation payroll > base salary payroll
    assert(corp.getTotalCompensationPayroll() > corp.getTotalPayroll());

    // Removing Engineering Manager (101) clears dept manager & subordinates cleanly
    assert(corp.removeEmployeeByID(101) == 1);
    assert(corp.getDepartmentAt(0)->getManagerID() == -1);
    assert(corp.getEmployeeAt(corp.findIndexByID(299))->getManagerID() == -1);

    // Removing a Department clears staff departmentID cleanly
    assert(corp.removeDepartmentByID(1) == 1);
    assert(corp.getEmployeeAt(corp.findIndexByID(299))->getDepartmentID() == -1);

    // Company Rule of Three preserves departments and polymorphic staff
    Company corpCopy(corp);
    assert(corpCopy.getDepartmentCount() == corp.getDepartmentCount());
    assert(corpCopy.getProjectCount() == corp.getProjectCount());
    assert(corpCopy.getProjectManagerCount() == corp.getProjectManagerCount());

    cout << "Specialized roles, partitions, mandatory PM & distribution passed." << endl;
    cout << "\nAll Employee, Project, Manager & Company tests passed!" << endl;
    return 0;
}

// --- Shared Interactive Picker Helpers ---

// filterMode: 0 = All Staff, 1 = Managers Only, 2 = ProjectManagers Only
static int pickStaffIndex(const Company& company, const ConsoleUI& ui,
                          const char* title, int filterMode) {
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
        int include = 1;
        if (filterMode == 1 && emp->isManager() == 0) include = 0;
        if (filterMode == 2 && emp->isProjectManager() == 0) include = 0;
        if (include != 0) {
            indexMap[matchCount] = i;
            ++matchCount;
        }
    }

    if (matchCount == 0) {
        delete[] indexMap;
        ui.drawBanner(title, company.getCompanyName());
        ui.showMessage(6, filterMode == 2 ? "No Project Managers found." : "No matching staff found.", 1);
        ui.waitForEsc();
        return -1;
    }

    char (*labelsBuf)[96] = new char[matchCount][96];
    const char** labels = new const char*[matchCount];
    for (int i = 0; i < matchCount; ++i) {
        const Employee* emp = company.getEmployeeAt(indexMap[i]);
        const char* tag = "EMP";
        if (emp->isProjectManager() != 0) tag = "PM ";
        else if (emp->isManager() != 0) tag = "MGR";
        else if (strcmp(emp->getRole(), "Engineer") == 0) tag = "ENG";
        else if (strcmp(emp->getRole(), "Salesperson") == 0) tag = "SLS";
        else if (strcmp(emp->getRole(), "HRSpecialist") == 0) tag = "HR ";

        snprintf(labelsBuf[i], 96, "[%s ID:%d] %-16s | Comp:%d | Proj:%d",
                 tag, emp->getID(), emp->getName(),
                 emp->calculateCompensation(), emp->get_num_of_projects());
        labels[i] = labelsBuf[i];
    }

    int picked = ui.showMenu(title, "Use Up/Down + Enter to choose (ESC to cancel)", labels, matchCount);
    int actualIndex = (picked >= 0) ? indexMap[picked] : -1;

    delete[] labels;
    delete[] labelsBuf;
    delete[] indexMap;
    return actualIndex;
}

static int pickDepartmentIndex(const Company& company, const ConsoleUI& ui, const char* title) {
    int n = company.getDepartmentCount();
    if (n <= 0) {
        ui.drawBanner(title, company.getCompanyName());
        ui.showMessage(6, "No departments created yet.", 1);
        ui.waitForEsc();
        return -1;
    }

    char (*labelsBuf)[96] = new char[n][96];
    const char** labels = new const char*[n];
    for (int i = 0; i < n; ++i) {
        const Department* d = company.getDepartmentAt(i);
        const Manager* mgr = (d->getManagerID() >= 0) ? company.getManagerByID(d->getManagerID()) : nullptr;
        const char* mgrName = (mgr != nullptr) ? mgr->getName() : "Vacant";
        snprintf(labelsBuf[i], 96, "[D#%d] %-20s | Mgr:%-14s | Staff:%d",
                 d->getID(), d->getName(), mgrName, d->getMemberCount());
        labels[i] = labelsBuf[i];
    }

    int choice = ui.showMenu(title, "Use Up/Down + Enter to choose (ESC to cancel)", labels, n);
    delete[] labels;
    delete[] labelsBuf;
    return choice;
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
        const Manager* pm = (p->getPMID() >= 0) ? company.getManagerByID(p->getPMID()) : nullptr;
        const char* pmName = (pm != nullptr) ? pm->getName() : "Unassigned";
        snprintf(labelsBuf[i], 96, "[P#%d] %-16s | %-10s | PM:%-12s",
                 p->getID(), p->getName(), p->getLocation(), pmName);
        labels[i] = labelsBuf[i];
    }

    int choice = ui.showMenu(title, "Use Up/Down + Enter to choose (ESC to cancel)", labels, n);
    delete[] labels;
    delete[] labelsBuf;
    return choice;
}

// --- Display Hierarchy Card ---

static void printFullHierarchyCard(const Company& company, const Employee* emp) {
    print_employee(*emp);

    if (emp->getDepartmentID() >= 0) {
        int dIdx = company.findDepartmentIndexByID(emp->getDepartmentID());
        if (dIdx != -1) {
            cout << "  Department: " << company.getDepartmentAt(dIdx)->getName()
                 << " (ID: " << emp->getDepartmentID() << ")" << endl;
        }
    }

    if (emp->getManagerID() >= 0) {
        int supIdx = company.findIndexByID(emp->getManagerID());
        if (supIdx != -1) {
            cout << "  Reports To: [ID: " << emp->getManagerID() << "] "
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
                    cout << "   * [" << sub->getRole() << " ID: " << sub->getID() << "] "
                         << sub->getName() << " (Comp: " << sub->calculateCompensation()
                         << ", Projects: " << sub->get_num_of_projects() << ")" << endl;
                }
            }
        }
    }
}

// --- Screen 1: Add Staff (Engineer / Salesperson / HRSpecialist / Manager / ProjectManager) ---

static void screenAddStaff(Company& company, const ConsoleUI& ui) {
    const char* roleOpts[] = {
        "Engineer (Specialization + Overtime)",
        "Salesperson (Sales + Commission %)",
        "HR Specialist (Focus Area + Hires)",
        "Department Manager (Department + Allowance)",
        "Project Manager (PMO + Methodology + PMP)"
    };
    int roleChoice = ui.showMenu("SELECT STAFF ROLE", company.getCompanyName(), roleOpts, 5);
    if (roleChoice < 0) return;

    ui.drawBanner("ADD NEW STAFF MEMBER", roleOpts[roleChoice]);

    int id = 0;
    int salary = 0;
    char nameBuf[100];

    ui.gotoxy(4, 5); cout << "Staff ID          :";
    ui.gotoxy(4, 6); cout << "Full Name         :";
    ui.gotoxy(4, 7); cout << "Base Salary       :";

    if (ui.readInt(25, 5, 10, &id, 0, 0, 12) == 0) return;
    if (company.findIndexByID(id) != -1) {
        ui.showMessage(14, "Error: A staff member with this ID already exists!", 1);
        ui.waitForKey();
        return;
    }
    if (ui.readLine(25, 6, 30, nameBuf, static_cast<int>(sizeof(nameBuf)), nullptr, 0, 12) == 0 ||
        nameBuf[0] == '\0') return;
    if (ui.readInt(25, 7, 10, &salary, 0, 0, 12) == 0) return;

    int added = 0;
    if (roleChoice == 0) {
        char spec[64];
        int otHours = 0;
        int otRate = 0;
        ui.gotoxy(4, 8);  cout << "Specialization    :";
        ui.gotoxy(4, 9);  cout << "Overtime Hours    :";
        ui.gotoxy(4, 10); cout << "Overtime Rate     :";
        if (ui.readLine(25, 8, 25, spec, static_cast<int>(sizeof(spec)), "Software", 0, 12) != 0 &&
            ui.readInt(25, 9, 6, &otHours, 1, 0, 12) != 0 &&
            ui.readInt(25, 10, 6, &otRate, 1, 100, 12) != 0) {
            added = company.addStaffToPartition(Engineer(id, nameBuf, salary, spec, otHours, otRate));
        }
    } else if (roleChoice == 1) {
        int sales = 0;
        int rate = 0;
        ui.gotoxy(4, 8); cout << "Total Sales       :";
        ui.gotoxy(4, 9); cout << "Commission (%)    :";
        if (ui.readInt(25, 8, 10, &sales, 1, 0, 12) != 0 &&
            ui.readInt(25, 9, 4, &rate, 1, 5, 12) != 0) {
            added = company.addStaffToPartition(Salesperson(id, nameBuf, salary, sales, rate));
        }
    } else if (roleChoice == 2) {
        char area[64];
        int hires = 0;
        int bonus = 0;
        ui.gotoxy(4, 8);  cout << "HR Focus Area     :";
        ui.gotoxy(4, 9);  cout << "Hires Completed   :";
        ui.gotoxy(4, 10); cout << "Bonus Per Hire    :";
        if (ui.readLine(25, 8, 25, area, static_cast<int>(sizeof(area)), "Recruiting", 0, 12) != 0 &&
            ui.readInt(25, 9, 6, &hires, 1, 0, 12) != 0 &&
            ui.readInt(25, 10, 6, &bonus, 1, 300, 12) != 0) {
            added = company.addStaffToPartition(HRSpecialist(id, nameBuf, salary, area, hires, bonus));
        }
    } else if (roleChoice == 3) {
        char dept[64];
        int allow = 0;
        ui.gotoxy(4, 8); cout << "Department Name   :";
        ui.gotoxy(4, 9); cout << "Mgmt Allowance    :";
        if (ui.readLine(25, 8, 25, dept, static_cast<int>(sizeof(dept)), "General", 0, 12) != 0 &&
            ui.readInt(25, 9, 8, &allow, 1, 2000, 12) != 0) {
            added = company.addManager(Manager(id, nameBuf, salary, dept, allow));
        }
    } else if (roleChoice == 4) {
        char method[40];
        int allow = 0;
        int pmp = 0;
        ui.gotoxy(4, 8);  cout << "PM Allowance      :";
        ui.gotoxy(4, 9);  cout << "Methodology       :";
        ui.gotoxy(4, 10); cout << "PMP (1=Yes,0=No)  :";
        if (ui.readInt(25, 8, 8, &allow, 1, 2500, 12) != 0 &&
            ui.readLine(25, 9, 20, method, static_cast<int>(sizeof(method)), "Agile", 0, 12) != 0 &&
            ui.readInt(25, 10, 2, &pmp, 1, 1, 12) != 0) {
            added = company.addStaffToPartition(
                ProjectManager(id, nameBuf, salary, "Project Management Office", allow, method, pmp));
        }
    }

    if (added != 0) {
        ui.showMessage(14, "Staff member added & partitioned successfully!", 0);
    } else {
        ui.showMessage(14, "Cancelled or failed to add staff.", 1);
    }
    ui.waitForKey();
}

// --- Screen 2: Departments & Partitions ---

static void screenDepartments(Company& company, const ConsoleUI& ui) {
    const char* opts[] = {
        "View Department Partitions & Details",
        "Create New Department Partition",
        "Assign Manager to Department",
        "Move Staff Member to Department"
    };

    while (1) {
        char sub[96];
        snprintf(sub, sizeof(sub), "%s | Departments: %d | Total Staff: %d",
                 company.getCompanyName(), company.getDepartmentCount(), company.getEmployeeCount());
        int ch = ui.showMenu("DEPARTMENTS & PARTITIONS", sub, opts, 4);
        if (ch < 0) break;

        if (ch == 0) {
            while (1) {
                int dIdx = pickDepartmentIndex(company, ui, "SELECT DEPARTMENT PARTITION");
                if (dIdx < 0) break;

                const Department* d = company.getDepartmentAt(dIdx);
                ui.drawBanner("DEPARTMENT PARTITION DETAILS", d->getName());
                ui.gotoxy(2, 5); d->print();
                ui.gotoxy(2, 6); cout << "Department Total Payroll: " << company.getDepartmentPayroll(d->getID());

                ui.gotoxy(2, 8);
                if (d->getManagerID() >= 0) {
                    const Manager* mgr = company.getManagerByID(d->getManagerID());
                    cout << "Department Manager: " << (mgr ? mgr->getName() : "Unknown")
                         << " (ID: " << d->getManagerID() << ")";
                } else {
                    cout << "Department Manager: Vacant";
                }

                ui.gotoxy(2, 10);
                cout << "Assigned Members (" << d->getMemberCount() << "):";
                for (int i = 0; i < d->getMemberCount(); ++i) {
                    int eIdx = company.findIndexByID(d->getMemberID(i));
                    ui.gotoxy(4, 11 + i);
                    if (eIdx != -1) {
                        const Employee* e = company.getEmployeeAt(eIdx);
                        cout << "- [" << e->getRole() << " ID:" << e->getID() << "] "
                             << e->getName() << " (Comp: " << e->calculateCompensation() << ")";
                    }
                }
                ui.waitForEsc("Press ESC to return to departments...");
            }
        } else if (ch == 1) {
            ui.drawBanner("CREATE DEPARTMENT PARTITION", company.getCompanyName());
            int did = 0;
            char dname[80];
            char drole[40];
            ui.gotoxy(4, 5); cout << "Department ID     :";
            ui.gotoxy(4, 6); cout << "Department Name   :";
            ui.gotoxy(4, 7); cout << "Target Role Type  :";
            if (ui.readInt(25, 5, 8, &did, 0, 0, 9) == 0) continue;
            if (company.findDepartmentIndexByID(did) != -1) {
                ui.showMessage(11, "Department ID already exists!", 1);
                ui.waitForKey();
                continue;
            }
            if (ui.readLine(25, 6, 30, dname, static_cast<int>(sizeof(dname)), nullptr, 0, 9) == 0 ||
                dname[0] == '\0') continue;
            if (ui.readLine(25, 7, 25, drole, static_cast<int>(sizeof(drole)), "Engineer", 0, 9) == 0) continue;

            company.addDepartment(Department(did, dname, drole));
            ui.showMessage(11, "Department partition created!", 0);
            ui.waitForKey();
        } else if (ch == 2) {
            int dIdx = pickDepartmentIndex(company, ui, "SELECT DEPARTMENT");
            if (dIdx < 0) continue;
            int mIdx = pickStaffIndex(company, ui, "SELECT MANAGER FOR DEPARTMENT", 1);
            if (mIdx < 0) continue;

            int did = company.getDepartmentAt(dIdx)->getID();
            int mid = company.getEmployeeAt(mIdx)->getID();
            ui.drawBanner("ASSIGN DEPARTMENT MANAGER", company.getCompanyName());
            if (company.assignDepartmentManager(did, mid) != 0) {
                ui.showMessage(6, "Department manager assigned and team linked!", 0);
            } else {
                ui.showMessage(6, "Failed to assign department manager.", 1);
            }
            ui.waitForKey();
        } else if (ch == 3) {
            int eIdx = pickStaffIndex(company, ui, "SELECT STAFF TO MOVE", 0);
            if (eIdx < 0) continue;
            int dIdx = pickDepartmentIndex(company, ui, "SELECT TARGET DEPARTMENT");
            if (dIdx < 0) continue;

            int eid = company.getEmployeeAt(eIdx)->getID();
            int did = company.getDepartmentAt(dIdx)->getID();
            ui.drawBanner("MOVE TO DEPARTMENT", company.getCompanyName());
            if (company.assignEmployeeToDepartment(eid, did) != 0) {
                ui.showMessage(6, "Staff member moved to department!", 0);
            } else {
                ui.showMessage(6, "Failed to move staff member.", 1);
            }
            ui.waitForKey();
        }
    }
}

// --- Screen 3: Projects (Mandatory PM + Location & Kind Distribution) ---

static void screenProjectsByAttribute(const Company& company, const ConsoleUI& ui, int byCategory) {
    int pCount = company.getProjectCount();
    if (pCount <= 0) {
        ui.drawBanner(byCategory ? "PROJECTS BY KIND" : "PROJECTS BY LOCATION", company.getCompanyName());
        ui.showMessage(6, "No projects in catalog.", 1);
        ui.waitForEsc();
        return;
    }

    char (*groups)[64] = new char[pCount][64];
    int groupCount = 0;
    for (int i = 0; i < pCount; ++i) {
        const char* val = byCategory ? company.getProjectAt(i)->getCategory()
                                     : company.getProjectAt(i)->getLocation();
        int seen = 0;
        for (int g = 0; g < groupCount; ++g) {
            if (eq_ci(groups[g], val) != 0) {
                seen = 1;
                break;
            }
        }
        if (seen == 0) {
            strncpy(groups[groupCount], val, 63);
            groups[groupCount][63] = '\0';
            ++groupCount;
        }
    }

    char (*labelsBuf)[96] = new char[groupCount][96];
    const char** labels = new const char*[groupCount];
    for (int g = 0; g < groupCount; ++g) {
        int cnt = byCategory ? company.getProjectCountByCategory(groups[g])
                             : company.getProjectCountByLocation(groups[g]);
        int bgt = byCategory ? company.getBudgetByCategory(groups[g])
                             : company.getBudgetByLocation(groups[g]);
        snprintf(labelsBuf[g], 96, "%-22s | Projects: %d | Total Budget: %d", groups[g], cnt, bgt);
        labels[g] = labelsBuf[g];
    }

    while (1) {
        int pick = ui.showMenu(byCategory ? "PROJECTS BY KIND / CATEGORY" : "PROJECTS BY LOCATION",
                               "Select a group to view its projects (ESC to return)", labels, groupCount);
        if (pick < 0) break;

        ui.drawBanner(groups[pick], byCategory ? "Projects in this Category" : "Projects in this Location");
        int row = 5;
        for (int i = 0; i < pCount; ++i) {
            const Project* p = company.getProjectAt(i);
            const char* val = byCategory ? p->getCategory() : p->getLocation();
            if (eq_ci(val, groups[pick]) != 0) {
                const Manager* pm = (p->getPMID() >= 0) ? company.getManagerByID(p->getPMID()) : nullptr;
                ui.gotoxy(2, row);
                p->print();
                cout << " | PM: " << (pm ? pm->getName() : "None");
                ++row;
            }
        }
        ui.waitForEsc();
    }

    delete[] labels;
    delete[] labelsBuf;
    delete[] groups;
}

static void screenViewProjectDetails(const Company& company, const ConsoleUI& ui) {
    while (1) {
        int pIdx = pickProjectIndex(company, ui, "COMPANY PROJECT CATALOG");
        if (pIdx < 0) break;

        const Project* p = company.getProjectAt(pIdx);
        ui.drawBanner("PROJECT DETAILS & TEAM", company.getCompanyName());
        ui.gotoxy(2, 5);
        p->print();

        ui.gotoxy(2, 7);
        if (p->getPMID() >= 0) {
            const Manager* pm = company.getManagerByID(p->getPMID());
            cout << "Responsible PM: " << (pm ? pm->getName() : "Unknown")
                 << " (ID: " << p->getPMID() << ")";
        } else {
            cout << "Responsible PM: Unassigned";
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
        "Distribution by Location",
        "Distribution by Kind / Category",
        "Create Project (Requires Project Manager)",
        "Assign / Change Project Manager (PM Only)",
        "Assign Staff Member to Project",
        "Remove Staff Member from Project",
        "Change Status / Update Project",
        "Delete Project from Company"
    };

    while (1) {
        char sub[96];
        snprintf(sub, sizeof(sub), "%s | Projects: %d | PMs: %d | Assignments: %d",
                 company.getCompanyName(), company.getProjectCount(),
                 company.getProjectManagerCount(), company.getTotalProjects());
        int choice = ui.showMenu("PROJECT MANAGEMENT (MANDATORY PM)", sub, menu, 9);
        if (choice < 0) break;

        if (choice == 0) {
            screenViewProjectDetails(company, ui);
        } else if (choice == 1) {
            screenProjectsByAttribute(company, ui, 0);
        } else if (choice == 2) {
            screenProjectsByAttribute(company, ui, 1);
        } else if (choice == 3) {
            if (company.getProjectManagerCount() <= 0) {
                ui.drawBanner("CREATE PROJECT", company.getCompanyName());
                ui.showMessage(6, "Cannot create project: add a ProjectManager first!", 1);
                ui.waitForKey();
                continue;
            }
            ui.drawBanner("CREATE PROJECT (MANDATORY PM)", company.getCompanyName());
            int pid = 0;
            int budget = 0;
            char pname[100];
            char ploc[100];
            char pcat[64];

            ui.gotoxy(4, 5); cout << "Project ID        :";
            ui.gotoxy(4, 6); cout << "Project Name      :";
            ui.gotoxy(4, 7); cout << "Location          :";
            ui.gotoxy(4, 8); cout << "Kind / Category   :";
            ui.gotoxy(4, 9); cout << "Budget            :";

            if (ui.readInt(25, 5, 10, &pid, 0, 0, 11) == 0) continue;
            if (company.findProjectIndexByID(pid) != -1) {
                ui.showMessage(13, "Error: Project ID already exists!", 1);
                ui.waitForKey();
                continue;
            }
            if (ui.readLine(25, 6, 30, pname, static_cast<int>(sizeof(pname)), nullptr, 0, 11) == 0 ||
                pname[0] == '\0') continue;
            if (ui.readLine(25, 7, 25, ploc, static_cast<int>(sizeof(ploc)), "Cairo", 0, 11) == 0) continue;
            if (ui.readLine(25, 8, 25, pcat, static_cast<int>(sizeof(pcat)), "Software", 0, 11) == 0) continue;
            if (ui.readInt(25, 9, 12, &budget, 1, 0, 11) == 0) continue;

            int pmIdx = pickStaffIndex(company, ui, "SELECT MANDATORY PROJECT MANAGER", 2);
            if (pmIdx < 0) {
                ui.drawBanner("CREATE PROJECT", company.getCompanyName());
                ui.showMessage(6, "Project creation cancelled: a PM is required.", 1);
                ui.waitForKey();
                continue;
            }
            int pmId = company.getEmployeeAt(pmIdx)->getID();
            ui.drawBanner("CREATE PROJECT", company.getCompanyName());
            if (company.createProjectWithPM(pid, pname, ploc, pcat, budget, pmId) != 0) {
                ui.showMessage(6, "Project created with assigned Project Manager!", 0);
            } else {
                ui.showMessage(6, "Failed to create project.", 1);
            }
            ui.waitForKey();
        } else if (choice == 4) {
            int pIdx = pickProjectIndex(company, ui, "SELECT PROJECT");
            if (pIdx < 0) continue;
            int pmIdx = pickStaffIndex(company, ui, "SELECT PROJECT MANAGER (PM ONLY)", 2);
            if (pmIdx < 0) continue;

            int pid = company.getProjectAt(pIdx)->getID();
            int pmId = company.getEmployeeAt(pmIdx)->getID();
            ui.drawBanner("ASSIGN PROJECT MANAGER", company.getCompanyName());
            if (company.assignProjectPM(pid, pmId) != 0) {
                ui.showMessage(6, "Project Manager assigned!", 0);
            } else {
                ui.showMessage(6, "Only a ProjectManager can lead a project.", 1);
            }
            ui.waitForKey();
        } else if (choice == 5) {
            int pIdx = pickProjectIndex(company, ui, "SELECT PROJECT");
            if (pIdx < 0) continue;
            int eIdx = pickStaffIndex(company, ui, "SELECT STAFF TO ASSIGN", 0);
            if (eIdx < 0) continue;

            ui.drawBanner("ASSIGN TO PROJECT", company.getCompanyName());
            if (company.assignProjectToEmployee(company.getProjectAt(pIdx)->getID(),
                                                  company.getEmployeeAt(eIdx)->getID()) != 0) {
                ui.showMessage(6, "Staff member assigned to project!", 0);
            } else {
                ui.showMessage(6, "Failed to assign staff member.", 1);
            }
            ui.waitForKey();
        } else if (choice == 6) {
            int pIdx = pickProjectIndex(company, ui, "SELECT PROJECT");
            if (pIdx < 0) continue;
            int eIdx = pickStaffIndex(company, ui, "SELECT STAFF TO REMOVE", 0);
            if (eIdx < 0) continue;

            ui.drawBanner("REMOVE FROM PROJECT", company.getCompanyName());
            if (company.removeEmployeeFromProject(company.getProjectAt(pIdx)->getID(),
                                                  company.getEmployeeAt(eIdx)->getID()) != 0) {
                ui.showMessage(6, "Staff member removed from project!", 0);
            } else {
                ui.showMessage(6, "Staff member was not on that project.", 1);
            }
            ui.waitForKey();
        } else if (choice == 7) {
            int pIdx = pickProjectIndex(company, ui, "SELECT PROJECT TO UPDATE");
            if (pIdx < 0) continue;
            const Project* p = company.getProjectAt(pIdx);
            int pid = p->getID();

            char pname[100];
            char ploc[100];
            char pcat[64];
            char pstat[32];
            int budget = p->getBudget();

            ui.drawBanner("UPDATE PROJECT", p->getName());
            ui.gotoxy(4, 5); cout << "Project Name      :";
            ui.gotoxy(4, 6); cout << "Location          :";
            ui.gotoxy(4, 7); cout << "Kind / Category   :";
            ui.gotoxy(4, 8); cout << "Status            :";
            ui.gotoxy(4, 9); cout << "Budget            :";

            if (ui.readLine(25, 5, 30, pname, static_cast<int>(sizeof(pname)), p->getName(), 0, 11) != 0 &&
                ui.readLine(25, 6, 25, ploc, static_cast<int>(sizeof(ploc)), p->getLocation(), 0, 11) != 0 &&
                ui.readLine(25, 7, 25, pcat, static_cast<int>(sizeof(pcat)), p->getCategory(), 0, 11) != 0 &&
                ui.readLine(25, 8, 20, pstat, static_cast<int>(sizeof(pstat)), p->getStatus(), 0, 11) != 0 &&
                ui.readInt(25, 9, 12, &budget, 1, p->getBudget(), 11) != 0) {
                company.updateProjectFull(pid, pname, ploc, pcat, pstat, budget);
                ui.showMessage(13, "Project updated & synced!", 0);
                ui.waitForKey();
            }
        } else if (choice == 8) {
            int pIdx = pickProjectIndex(company, ui, "DELETE PROJECT");
            if (pIdx < 0) continue;
            int pid = company.getProjectAt(pIdx)->getID();
            const char* confirm[] = { "No, keep project", "Yes, delete project" };
            if (ui.showMenu("CONFIRM PROJECT DELETION", company.getProjectAt(pIdx)->getName(), confirm, 2) == 1) {
                ui.drawBanner("DELETE PROJECT", company.getCompanyName());
                company.removeProjectByID(pid);
                ui.showMessage(6, "Project deleted and detached from PM & staff.", 0);
                ui.waitForKey();
            }
        }
    }
}

// --- Screen 4: Display All Staff & Hierarchy ---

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

// --- Screen 5: Manage Teams (Managers & Subordinates) ---

static void screenManageTeams(Company& company, const ConsoleUI& ui) {
    const char* opts[] = {
        "View Manager's Team & Managed Projects",
        "Assign Staff Under a Manager",
        "Unassign Staff from Manager"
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
            int eIdx = pickStaffIndex(company, ui, "SELECT STAFF TO ASSIGN", 0);
            if (eIdx < 0) continue;
            int mIdx = pickStaffIndex(company, ui, "SELECT SUPERVISING MANAGER", 1);
            if (mIdx < 0) continue;

            ui.drawBanner("ASSIGN TO MANAGER", company.getCompanyName());
            if (company.assignEmployeeToManager(company.getEmployeeAt(eIdx)->getID(),
                                                company.getEmployeeAt(mIdx)->getID()) != 0) {
                ui.showMessage(6, "Staff member assigned under Manager!", 0);
            } else {
                ui.showMessage(6, "Cannot assign (e.g., cannot report to self).", 1);
            }
            ui.waitForKey();
        } else if (choice == 2) {
            int eIdx = pickStaffIndex(company, ui, "SELECT STAFF TO UNASSIGN", 0);
            if (eIdx < 0) continue;
            ui.drawBanner("UNASSIGN FROM MANAGER", company.getCompanyName());
            company.unassignEmployeeFromManager(company.getEmployeeAt(eIdx)->getID());
            ui.showMessage(6, "Manager link cleared.", 0);
            ui.waitForKey();
        }
    }
}

// --- Screen 6: Search & Modify Staff ---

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
            query[0] == '\0') return;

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

static void screenModifyStaff(Company& company, const ConsoleUI& ui) {
    int idx = pickStaffIndex(company, ui, "MODIFY STAFF MEMBER", 0);
    if (idx < 0) return;

    int empId = company.getEmployeeAt(idx)->getID();
    const char* actions[] = {
        "Edit Name & Base Salary",
        "Give Salary Bonus (+ operator)",
        "Increment Salary (++ operator)",
        "Add Prefix / Suffix to Name (+ operator)",
        "Edit Department Label (Managers only)"
    };

    while (1) {
        const Employee* emp = company.getEmployeeAt(company.findIndexByID(empId));
        if (emp == nullptr) break;

        char sub[96];
        snprintf(sub, sizeof(sub), "[%s ID:%d] %s | Base:%d | TotalComp:%d",
                 emp->getRole(), emp->getID(), emp->getName(),
                 emp->getSalary(), emp->calculateCompensation());
        int act = ui.showMenu("MODIFY STAFF MEMBER", sub, actions, 5);
        if (act < 0) break;

        ui.drawBanner("MODIFY STAFF MEMBER", sub);
        if (act == 0) {
            char nameBuf[100];
            int sal = emp->getSalary();
            ui.gotoxy(4, 5); cout << "New Name          :";
            ui.gotoxy(4, 6); cout << "New Base Salary   :";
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
                ui.showMessage(6, "Only Managers have a department label.", 1);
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

static void screenSearchAndModify(Company& company, const ConsoleUI& ui) {
    const char* opts[] = { "Search Staff (ID / Name)", "Modify Staff Member" };
    while (1) {
        int ch = ui.showMenu("SEARCH & MODIFY STAFF", company.getCompanyName(), opts, 2);
        if (ch < 0) break;
        if (ch == 0) screenSearchStaff(company, ui);
        else screenModifyStaff(company, ui);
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
            ui.showMessage(6, "Removed and cleaned up all department/team/project links.", 0);
        } else {
            ui.showMessage(6, "Failed to remove staff member.", 1);
        }
        ui.waitForKey();
    }
}

// --- Screen 8: Analytics, Compare & Unit Tests ---

static void screenAnalyticsAndTests(const Company& company, const ConsoleUI& ui) {
    const char* menu[] = {
        "Company Summary, Breakdown & Top Performer",
        "Compare Two Staff (>, <, ==, +)",
        "Run Automated Unit Tests"
    };

    while (1) {
        int ch = ui.showMenu("ANALYTICS, COMPARE & TESTS", company.getCompanyName(), menu, 3);
        if (ch < 0) break;

        if (ch == 0) {
            ui.drawBanner("COMPANY ANALYTICS", company.getCompanyName());
            ui.gotoxy(4, 5);
            cout << "Staff Total: " << company.getEmployeeCount()
                 << " (Eng:" << company.getStaffCountByRole("Engineer")
                 << ", Sales:" << company.getStaffCountByRole("Salesperson")
                 << ", HR:" << company.getStaffCountByRole("HRSpecialist")
                 << ", Mgr:" << company.getStaffCountByRole("Manager")
                 << ", PM:" << company.getProjectManagerCount() << ")";
            ui.gotoxy(4, 6);
            cout << "Base Payroll: " << company.getTotalPayroll()
                 << " | Total Compensation Payroll: " << company.getTotalCompensationPayroll();
            ui.gotoxy(4, 7);
            cout << "Departments: " << company.getDepartmentCount()
                 << " | Catalog Projects: " << company.getProjectCount()
                 << " (Cairo:" << company.getProjectCountByLocation("Cairo")
                 << ", Giza:" << company.getProjectCountByLocation("Giza")
                 << ", Alex:" << company.getProjectCountByLocation("Alexandria") << ")";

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
            ui.drawBanner("AUTOMATED UNIT TESTS", "Verifying All Stage 1-5 Classes");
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
        "Add Staff (Eng / Sales / HR / Mgr / PM)",
        "Departments & Partitions",
        "Projects (Mandatory PM, Location & Kind)",
        "Display All Staff & Hierarchy",
        "Manage Teams (Managers & Subordinates)",
        "Search & Modify Staff",
        "Remove Staff Member",
        "Analytics, Compare & Unit Tests",
        "Exit"
    };

    while (1) {
        char subtitle[96];
        snprintf(subtitle, sizeof(subtitle), "%s | Depts:%d | Staff:%d | Projects:%d | Payroll:%d",
                 company.getCompanyName(), company.getDepartmentCount(),
                 company.getEmployeeCount(), company.getProjectCount(),
                 company.getTotalCompensationPayroll());

        int choice = ui.showMenu("COMPANY HR MANAGEMENT SYSTEM", subtitle, menuItems, 9);
        if (choice == -1 || choice == 8) {
            ui.drawBanner("GOODBYE", company.getCompanyName());
            ui.showMessage(5, "Exiting Company HR Management System.", 0);
            ui.gotoxy(0, 8);
            break;
        }

        switch (choice) {
            case 0: screenAddStaff(company, ui); break;
            case 1: screenDepartments(company, ui); break;
            case 2: screenManageProjects(company, ui); break;
            case 3: screenDisplayAll(company, ui); break;
            case 4: screenManageTeams(company, ui); break;
            case 5: screenSearchAndModify(company, ui); break;
            case 6: screenRemoveStaff(company, ui); break;
            case 7: screenAnalyticsAndTests(company, ui); break;
            default: break;
        }
    }

    return 0;
}
