#ifndef STAFF_ROLES_H
#define STAFF_ROLES_H

#include "Manager.h"

/**
 * @brief Specialized Engineer role inheriting from Employee.
 *
 * Tracks engineering specialization and overtime compensation.
 */
class Engineer : public Employee {
private:
    char* specialization;
    int overtimeHours;
    int overtimeRate;

public:
    Engineer();
    Engineer(int id, const char name[], int salary,
             const char specialization[] = "Software",
             int overtimeHours = 0, int overtimeRate = 0);
    Engineer(const Engineer& other);
    Engineer& operator=(const Engineer& other);
    ~Engineer() override;

    Employee* clone() const override;
    const char* getRole() const override;
    int calculateCompensation() const override;
    void printDetails() const override;

    const char* getSpecialization() const;
    void setSpecialization(const char* spec);
    int getOvertimeHours() const;
    void setOvertimeHours(int hours);
    int getOvertimeRate() const;
    void setOvertimeRate(int rate);
};

/**
 * @brief Specialized Salesperson role inheriting from Employee.
 *
 * Tracks total sales achieved and commission percentage.
 */
class Salesperson : public Employee {
private:
    int totalSales;
    int commissionRate; // Percentage, e.g. 5 means 5%

public:
    Salesperson();
    Salesperson(int id, const char name[], int salary,
                int totalSales = 0, int commissionRate = 0);
    Salesperson(const Salesperson& other);
    Salesperson& operator=(const Salesperson& other);
    ~Salesperson() override;

    Employee* clone() const override;
    const char* getRole() const override;
    int calculateCompensation() const override;
    void printDetails() const override;

    int getTotalSales() const;
    void setTotalSales(int sales);
    int getCommissionRate() const;
    void setCommissionRate(int rate);
};

/**
 * @brief Specialized HRSpecialist role inheriting from Employee.
 *
 * Tracks HR focus area and per-hire bonus compensation.
 */
class HRSpecialist : public Employee {
private:
    char* focusArea;
    int hiresCompleted;
    int hireBonus;

public:
    HRSpecialist();
    HRSpecialist(int id, const char name[], int salary,
                 const char focusArea[] = "Recruiting",
                 int hiresCompleted = 0, int hireBonus = 0);
    HRSpecialist(const HRSpecialist& other);
    HRSpecialist& operator=(const HRSpecialist& other);
    ~HRSpecialist() override;

    Employee* clone() const override;
    const char* getRole() const override;
    int calculateCompensation() const override;
    void printDetails() const override;

    const char* getFocusArea() const;
    void setFocusArea(const char* area);
    int getHiresCompleted() const;
    void setHiresCompleted(int hires);
    int getHireBonus() const;
    void setHireBonus(int bonus);
};

/**
 * @brief Project Manager role using multi-level inheritance (Employee -> Manager -> ProjectManager).
 *
 * Every Project in Company must be led by a ProjectManager (`isProjectManager() == 1`).
 */
class ProjectManager : public Manager {
private:
    char* methodology;   // e.g., "Agile", "Scrum", "Waterfall"
    int pmpCertified;    // 1 = certified (+1500 bonus), 0 = not certified

public:
    ProjectManager();
    ProjectManager(int id, const char name[], int salary,
                   const char department[] = "PMO", int allowance = 0,
                   const char methodology[] = "Agile", int pmpCertified = 0);
    ProjectManager(const ProjectManager& other);
    ProjectManager& operator=(const ProjectManager& other);
    ~ProjectManager() override;

    Employee* clone() const override;
    const char* getRole() const override;
    int isManager() const override;
    int isProjectManager() const override;
    int calculateCompensation() const override;
    void printDetails() const override;

    const char* getMethodology() const;
    void setMethodology(const char* method);
    int isPMPCertified() const;
    void setPMPCertified(int certified);
};

#endif
