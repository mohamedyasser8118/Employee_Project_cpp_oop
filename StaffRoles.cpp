#include <iostream>
#include <cstring>
#include "StaffRoles.h"

using namespace std;

// --- Internal helper ---

static char* dup_role_cstr(const char* src, const char* fallback) {
    const char* value = (src != nullptr) ? src : fallback;
    char* dst = new char[strlen(value) + 1];
    strcpy(dst, value);
    return dst;
}

// ============================================================================
// Engineer
// ============================================================================

Engineer::Engineer() : Employee() {
    this->specialization = dup_role_cstr("Software", "Software");
    this->overtimeHours = 0;
    this->overtimeRate = 0;
}

Engineer::Engineer(int id, const char name[], int salary,
                   const char specialization[], int overtimeHours, int overtimeRate)
    : Employee(id, name, salary) {
    this->specialization = dup_role_cstr(specialization, "Software");
    this->overtimeHours = (overtimeHours > 0) ? overtimeHours : 0;
    this->overtimeRate = (overtimeRate > 0) ? overtimeRate : 0;
}

Engineer::Engineer(const Engineer& other) : Employee(other) {
    this->specialization = dup_role_cstr(other.specialization, "Software");
    this->overtimeHours = other.overtimeHours;
    this->overtimeRate = other.overtimeRate;
}

Engineer& Engineer::operator=(const Engineer& other) {
    if (this == &other) return *this;

    Employee::operator=(other);
    char* nextSpec = dup_role_cstr(other.specialization, "Software");
    delete[] this->specialization;
    this->specialization = nextSpec;
    this->overtimeHours = other.overtimeHours;
    this->overtimeRate = other.overtimeRate;
    return *this;
}

Engineer::~Engineer() {
    delete[] this->specialization;
    this->specialization = nullptr;
}

Employee* Engineer::clone() const {
    return new Engineer(*this);
}

const char* Engineer::getRole() const {
    return "Engineer";
}

int Engineer::calculateCompensation() const {
    return this->salary + (this->overtimeHours * this->overtimeRate);
}

void Engineer::printDetails() const {
    cout << "[" << getRole() << " - " << this->specialization << "] ID : " << this->ID
         << " | Name : " << this->name
         << " | Base : " << this->salary
         << " | Total Comp : " << calculateCompensation();
    if (this->departmentID >= 0) {
        cout << " | Dept ID : " << this->departmentID;
    }
    if (this->managerID >= 0) {
        cout << " | Manager ID : " << this->managerID;
    }
    cout << " | Projects : " << this->num_of_projects << endl;
    print_projects();
}

const char* Engineer::getSpecialization() const {
    return this->specialization;
}

void Engineer::setSpecialization(const char* spec) {
    char* next = dup_role_cstr(spec, "Software");
    delete[] this->specialization;
    this->specialization = next;
}

int Engineer::getOvertimeHours() const {
    return this->overtimeHours;
}

void Engineer::setOvertimeHours(int hours) {
    this->overtimeHours = (hours > 0) ? hours : 0;
}

int Engineer::getOvertimeRate() const {
    return this->overtimeRate;
}

void Engineer::setOvertimeRate(int rate) {
    this->overtimeRate = (rate > 0) ? rate : 0;
}

// ============================================================================
// Salesperson
// ============================================================================

Salesperson::Salesperson() : Employee() {
    this->totalSales = 0;
    this->commissionRate = 0;
}

Salesperson::Salesperson(int id, const char name[], int salary,
                         int totalSales, int commissionRate)
    : Employee(id, name, salary) {
    this->totalSales = (totalSales > 0) ? totalSales : 0;
    this->commissionRate = (commissionRate > 0) ? commissionRate : 0;
}

Salesperson::Salesperson(const Salesperson& other) : Employee(other) {
    this->totalSales = other.totalSales;
    this->commissionRate = other.commissionRate;
}

Salesperson& Salesperson::operator=(const Salesperson& other) {
    if (this == &other) return *this;
    Employee::operator=(other);
    this->totalSales = other.totalSales;
    this->commissionRate = other.commissionRate;
    return *this;
}

Salesperson::~Salesperson() {
}

Employee* Salesperson::clone() const {
    return new Salesperson(*this);
}

const char* Salesperson::getRole() const {
    return "Salesperson";
}

int Salesperson::calculateCompensation() const {
    return this->salary + ((this->totalSales * this->commissionRate) / 100);
}

void Salesperson::printDetails() const {
    cout << "[" << getRole() << "] ID : " << this->ID
         << " | Name : " << this->name
         << " | Base : " << this->salary
         << " | Sales : " << this->totalSales
         << " (" << this->commissionRate << "%)"
         << " | Total Comp : " << calculateCompensation();
    if (this->departmentID >= 0) {
        cout << " | Dept ID : " << this->departmentID;
    }
    if (this->managerID >= 0) {
        cout << " | Manager ID : " << this->managerID;
    }
    cout << " | Projects : " << this->num_of_projects << endl;
    print_projects();
}

int Salesperson::getTotalSales() const {
    return this->totalSales;
}

void Salesperson::setTotalSales(int sales) {
    this->totalSales = (sales > 0) ? sales : 0;
}

int Salesperson::getCommissionRate() const {
    return this->commissionRate;
}

void Salesperson::setCommissionRate(int rate) {
    this->commissionRate = (rate > 0) ? rate : 0;
}

// ============================================================================
// HRSpecialist
// ============================================================================

HRSpecialist::HRSpecialist() : Employee() {
    this->focusArea = dup_role_cstr("Recruiting", "Recruiting");
    this->hiresCompleted = 0;
    this->hireBonus = 0;
}

HRSpecialist::HRSpecialist(int id, const char name[], int salary,
                           const char focusArea[], int hiresCompleted, int hireBonus)
    : Employee(id, name, salary) {
    this->focusArea = dup_role_cstr(focusArea, "Recruiting");
    this->hiresCompleted = (hiresCompleted > 0) ? hiresCompleted : 0;
    this->hireBonus = (hireBonus > 0) ? hireBonus : 0;
}

HRSpecialist::HRSpecialist(const HRSpecialist& other) : Employee(other) {
    this->focusArea = dup_role_cstr(other.focusArea, "Recruiting");
    this->hiresCompleted = other.hiresCompleted;
    this->hireBonus = other.hireBonus;
}

HRSpecialist& HRSpecialist::operator=(const HRSpecialist& other) {
    if (this == &other) return *this;
    Employee::operator=(other);
    char* nextArea = dup_role_cstr(other.focusArea, "Recruiting");
    delete[] this->focusArea;
    this->focusArea = nextArea;
    this->hiresCompleted = other.hiresCompleted;
    this->hireBonus = other.hireBonus;
    return *this;
}

HRSpecialist::~HRSpecialist() {
    delete[] this->focusArea;
    this->focusArea = nullptr;
}

Employee* HRSpecialist::clone() const {
    return new HRSpecialist(*this);
}

const char* HRSpecialist::getRole() const {
    return "HRSpecialist";
}

int HRSpecialist::calculateCompensation() const {
    return this->salary + (this->hiresCompleted * this->hireBonus);
}

void HRSpecialist::printDetails() const {
    cout << "[" << getRole() << " - " << this->focusArea << "] ID : " << this->ID
         << " | Name : " << this->name
         << " | Base : " << this->salary
         << " | Hires : " << this->hiresCompleted
         << " | Total Comp : " << calculateCompensation();
    if (this->departmentID >= 0) {
        cout << " | Dept ID : " << this->departmentID;
    }
    if (this->managerID >= 0) {
        cout << " | Manager ID : " << this->managerID;
    }
    cout << " | Projects : " << this->num_of_projects << endl;
    print_projects();
}

const char* HRSpecialist::getFocusArea() const {
    return this->focusArea;
}

void HRSpecialist::setFocusArea(const char* area) {
    char* next = dup_role_cstr(area, "Recruiting");
    delete[] this->focusArea;
    this->focusArea = next;
}

int HRSpecialist::getHiresCompleted() const {
    return this->hiresCompleted;
}

void HRSpecialist::setHiresCompleted(int hires) {
    this->hiresCompleted = (hires > 0) ? hires : 0;
}

int HRSpecialist::getHireBonus() const {
    return this->hireBonus;
}

void HRSpecialist::setHireBonus(int bonus) {
    this->hireBonus = (bonus > 0) ? bonus : 0;
}

// ============================================================================
// ProjectManager (Employee -> Manager -> ProjectManager)
// ============================================================================

ProjectManager::ProjectManager() : Manager() {
    this->methodology = dup_role_cstr("Agile", "Agile");
    this->pmpCertified = 0;
}

ProjectManager::ProjectManager(int id, const char name[], int salary,
                               const char department[], int allowance,
                               const char methodology[], int pmpCertified)
    : Manager(id, name, salary, department, allowance) {
    this->methodology = dup_role_cstr(methodology, "Agile");
    this->pmpCertified = (pmpCertified != 0) ? 1 : 0;
}

ProjectManager::ProjectManager(const ProjectManager& other) : Manager(other) {
    this->methodology = dup_role_cstr(other.methodology, "Agile");
    this->pmpCertified = other.pmpCertified;
}

ProjectManager& ProjectManager::operator=(const ProjectManager& other) {
    if (this == &other) return *this;
    Manager::operator=(other);
    char* nextMethod = dup_role_cstr(other.methodology, "Agile");
    delete[] this->methodology;
    this->methodology = nextMethod;
    this->pmpCertified = other.pmpCertified;
    return *this;
}

ProjectManager::~ProjectManager() {
    delete[] this->methodology;
    this->methodology = nullptr;
}

Employee* ProjectManager::clone() const {
    return new ProjectManager(*this);
}

const char* ProjectManager::getRole() const {
    return "ProjectManager";
}

int ProjectManager::isManager() const {
    return 1;
}

int ProjectManager::isProjectManager() const {
    return 1;
}

int ProjectManager::calculateCompensation() const {
    return Manager::calculateCompensation() + (this->pmpCertified != 0 ? 1500 : 0);
}

void ProjectManager::printDetails() const {
    cout << "[" << getRole() << " - " << getDepartment() << "] ID : " << this->ID
         << " | Name : " << this->name
         << " | Base : " << this->salary
         << " | Total Comp : " << calculateCompensation()
         << " | Method : " << this->methodology
         << " | PMP : " << (this->pmpCertified != 0 ? "Yes" : "No")
         << " | Led Projects : " << getManagedProjectCount()
         << " | Direct Reports : " << getTeamCount() << endl;
    if (this->num_of_projects > 0) {
        cout << "   Assigned Work:" << endl;
        print_projects();
    }
}

const char* ProjectManager::getMethodology() const {
    return this->methodology;
}

void ProjectManager::setMethodology(const char* method) {
    char* next = dup_role_cstr(method, "Agile");
    delete[] this->methodology;
    this->methodology = next;
}

int ProjectManager::isPMPCertified() const {
    return this->pmpCertified;
}

void ProjectManager::setPMPCertified(int certified) {
    this->pmpCertified = (certified != 0) ? 1 : 0;
}
