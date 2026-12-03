#ifndef COMPANY_H
#define COMPANY_H

#include "Employee.h"
#include "Manager.h"
#include "StaffRoles.h"
#include "Department.h"
#include "Project.h"

/**
 * @brief Manages polymorphic staff (Engineer, Salesperson, HRSpecialist, Manager, ProjectManager),
 *        Department partitions per role type, and Company-owned Projects with mandatory PMs.
 *
 * Uses `Employee** staff` with `clone()` for polymorphic deep copying,
 * `Department* departments` for organizational partitions, and `Project* projects`
 * categorized by location and kind. Implements the Rule of Three and uses no `std::string` or `bool`.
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
    Department* departments;
    int departmentCount;
    int departmentCapacity;

    void resizeStaff(int newCapacity);
    void resizeProjects(int newCapacity);
    void resizeDepartments(int newCapacity);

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
    int getProjectManagerCount() const;
    int getStaffCountByRole(const char* role) const;

    // --- Staff Read / Search Accessors ---
    const Employee* getEmployeeAt(int index) const;
    Employee* getEmployeeAt(int index);
    const Manager* getManagerByID(int id) const;
    Manager* getManagerByID(int id);
    const ProjectManager* getProjectManagerByID(int id) const;
    ProjectManager* getProjectManagerByID(int id);
    int findIndexByID(int id) const;
    int findIndexByName(const char* query, int startIndex = 0) const;

    // --- Staff CRUD & Operator-Based Updates (return 1 on success, 0 on failure) ---
    int addEmployee(const Employee& emp);
    int addManager(const Manager& mgr);
    int addStaffToPartition(const Employee& emp);
    int removeEmployeeByID(int id);
    int updateEmployee(int id, const char* newName, int newSalary);
    int updateManagerDepartment(int mgrId, const char* newDept);
    int giveBonus(int id, int bonus);
    int incrementSalary(int id);
    int addNamePrefix(int id, const char* prefix);
    int addNameSuffix(int id, const char* suffix);

    // --- Department Partition Management ---
    int getDepartmentCount() const;
    const Department* getDepartmentAt(int index) const;
    Department* getDepartmentAt(int index);
    int findDepartmentIndexByID(int deptId) const;
    int findDepartmentIndexByRole(const char* roleType) const;
    int addDepartment(const Department& dept);
    int removeDepartmentByID(int deptId);
    int assignDepartmentManager(int deptId, int mgrId);
    int assignEmployeeToDepartment(int empId, int deptId);
    int getDepartmentPayroll(int deptId) const;

    // --- Company-Controlled Project Catalog & Mandatory PM ---
    int getProjectCount() const;
    const Project* getProjectAt(int index) const;
    Project* getProjectAt(int index);
    int findProjectIndexByID(int projId) const;
    int addProject(const Project& proj);
    int createProjectWithPM(int id, const char* name, const char* location,
                            const char* category, int budget, int pmId);
    int updateProject(int projId, const char* name, const char* location, int budget);
    int updateProjectFull(int projId, const char* name, const char* location,
                          const char* category, const char* status, int budget);
    int setProjectStatus(int projId, const char* status);
    int removeProjectByID(int projId);
    int assignProjectManager(int projId, int mgrId);
    int assignProjectPM(int projId, int pmId);
    int assignProjectToEmployee(int projId, int empId);
    int removeEmployeeFromProject(int projId, int empId);

    // Convenience project helpers synced with the Company catalog
    int addProjectToEmployee(int empId, int projId, const char* projName, const char* projLoc);
    int updateEmployeeProject(int empId, int projIndex, int projId, const char* projName, const char* projLoc);

    // --- Manager <-> Employee Hierarchy ---
    int assignEmployeeToManager(int empId, int mgrId);
    int unassignEmployeeFromManager(int empId);

    // --- Distribution & Payroll Analytics ---
    int getProjectCountByLocation(const char* location) const;
    int getProjectCountByCategory(const char* category) const;
    int getBudgetByLocation(const char* location) const;
    int getBudgetByCategory(const char* category) const;
    int getTotalPayroll() const;
    int getTotalCompensationPayroll() const;
    int getTotalProjects() const;
    int getTopPerformerIndex() const;
    void seedSampleData();
};

#endif
