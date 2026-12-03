#ifndef COMPANY_H
#define COMPANY_H

#include "Employee.h"
#include "Manager.h"
#include "Project.h"

/**
 * @brief Manages polymorphic staff (Employees & Managers), company-owned Projects,
 *        and Manager -> Employee / Project assignments.
 *
 * Uses `Employee** staff` with `clone()` so Manager objects retain full derived state,
 * and owns the master `Project* projects` catalog with referential integrity on removals.
 * Implements the Rule of Three and uses no `std::string` or `bool`.
 */
class Company {
private:
    char* companyName;
    Employee** staff;
    int count;
    int capacity;
    Project* projects;
    int projectCount;
    int projectCapacity;

    void resizeStaff(int newCapacity);
    void resizeProjects(int newCapacity);

public:
    // --- Constructors & Destructor (Rule of Three) ---
    Company(const char* name = "TechCorp Solutions");
    Company(const Company& other);
    Company& operator=(const Company& other);
    ~Company();

    // --- Company Metadata ---
    const char* getCompanyName() const;
    void setCompanyName(const char* name);
    int getEmployeeCount() const;
    int getManagerCount() const;

    // --- Staff Read / Search Accessors ---
    const Employee* getEmployeeAt(int index) const;
    Employee* getEmployeeAt(int index);
    const Manager* getManagerByID(int id) const;
    Manager* getManagerByID(int id);
    int findIndexByID(int id) const;
    int findIndexByName(const char* query, int startIndex = 0) const;

    // --- Staff CRUD & Operator-Based Updates (return 1 on success, 0 on failure) ---
    int addEmployee(const Employee& emp);
    int addManager(const Manager& mgr);
    int removeEmployeeByID(int id);
    int updateEmployee(int id, const char* newName, int newSalary);
    int updateManagerDepartment(int mgrId, const char* newDept);
    int giveBonus(int id, int bonus);
    int incrementSalary(int id);
    int addNamePrefix(int id, const char* prefix);
    int addNameSuffix(int id, const char* suffix);

    // --- Company-Controlled Project Catalog & Assignments ---
    int getProjectCount() const;             // Number of projects in the Company catalog
    const Project* getProjectAt(int index) const;
    Project* getProjectAt(int index);
    int findProjectIndexByID(int projId) const;
    int addProject(const Project& proj);
    int updateProject(int projId, const char* name, const char* location, int budget);
    int removeProjectByID(int projId);
    int assignProjectManager(int projId, int mgrId);
    int assignProjectToEmployee(int projId, int empId);
    int removeEmployeeFromProject(int projId, int empId);

    // Legacy/convenience project helpers synced with the Company catalog
    int addProjectToEmployee(int empId, int projId, const char* projName, const char* projLoc);
    int updateEmployeeProject(int empId, int projIndex, int projId, const char* projName, const char* projLoc);

    // --- Manager <-> Employee Hierarchy ---
    int assignEmployeeToManager(int empId, int mgrId);
    int unassignEmployeeFromManager(int empId);

    // --- Analytics & Sample Data ---
    int getTotalPayroll() const;
    int getTotalProjects() const;            // Total project assignments across staff
    int getTopPerformerIndex() const;
    void seedSampleData();
};

#endif
