#ifndef MANAGER_H
#define MANAGER_H

#include "Employee.h"

/**
 * @brief Derived class representing a Manager who inherits from Employee.
 *
 * Adds:
 * - Department ownership (`department`)
 * - Direct reports (`teamIDs` of employees working under this manager)
 * - Project responsibility (`managedProjectIDs` of company projects led by this manager)
 *
 * Overrides virtual methods (`clone`, `getRole`, `isManager`, `printDetails`)
 * for safe polymorphic storage inside Company. Uses no `std::string` or `bool`.
 */
class Manager : public Employee {
private:
    char* department;
    int* teamIDs;
    int teamCount;
    int teamCapacity;
    int* managedProjectIDs;
    int managedProjectCount;
    int managedProjectCapacity;

    void resizeTeam(int newCap);
    void resizeManagedProjects(int newCap);

protected:
    int managementAllowance;

public:
    // --- Constructors & Destructor (Rule of Three) ---
    Manager();
    Manager(int ID, const char name[], int salary,
            const char department[] = "General", int managementAllowance = 0);
    Manager(const Manager& other);
    Manager& operator=(const Manager& other);
    ~Manager() override;

    // --- Polymorphic Overrides ---
    Employee* clone() const override;
    const char* getRole() const override;
    int isManager() const override;
    int calculateCompensation() const override;
    void printDetails() const override;

    // --- Department & Allowance ---
    const char* getDepartment() const;
    void setDepartment(const char* dept);
    int getManagementAllowance() const;
    void setManagementAllowance(int allowance);

    // --- Team / Direct Reports Management (ID-based) ---
    int addTeamMember(int empId);
    int removeTeamMember(int empId);
    int hasTeamMember(int empId) const;
    int getTeamCount() const;
    int getTeamMemberID(int index) const;

    // --- Managed Projects Responsibility (ID-based) ---
    int addManagedProject(int projId);
    int removeManagedProject(int projId);
    int hasManagedProject(int projId) const;
    int getManagedProjectCount() const;
    int getManagedProjectID(int index) const;
};

#endif
