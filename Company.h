#ifndef COMPANY_H
#define COMPANY_H

#include "Employee.h"

/**
 * @brief Manages a dynamic collection of Employees for a company.
 *
 * Implements the Rule of Three (copy constructor, copy assignment, destructor)
 * to safely own the dynamic `Employee*` array and `companyName`.
 * Contains pure business logic with zero console I/O.
 */
class Company {
private:
    char* companyName;
    Employee* employees;
    int count;
    int capacity;

    void resize(int newCapacity);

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

    // --- Read / Search Accessors ---
    const Employee* getEmployeeAt(int index) const;
    Employee* getEmployeeAt(int index);
    int findIndexByID(int id) const;
    int findIndexByName(const char* query, int startIndex = 0) const;

    // --- CRUD & Employee Operations (return 1 on success, 0 on failure) ---
    int addEmployee(const Employee& emp);
    int removeEmployeeByID(int id);
    int updateEmployee(int id, const char* newName, int newSalary);
    int giveBonus(int id, int bonus);
    int incrementSalary(int id);
    int addNamePrefix(int id, const char* prefix);
    int addNameSuffix(int id, const char* suffix);

    // --- Project Operations ---
    int addProjectToEmployee(int empId, int projId, const char* projName, const char* projLoc);
    int updateEmployeeProject(int empId, int projIndex, int projId, const char* projName, const char* projLoc);

    // --- Analytics & Sample Data ---
    int getTotalPayroll() const;
    int getTotalProjects() const;
    int getTopPerformerIndex() const;
    void seedSampleData();
};

#endif
