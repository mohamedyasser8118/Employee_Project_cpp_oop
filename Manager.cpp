#include <iostream>
#include <cstring>
#include "Manager.h"

using namespace std;

// --- Internal helpers ---

static char* dup_manager_cstr(const char* src) {
    if (src == nullptr) {
        char* empty = new char[1];
        empty[0] = '\0';
        return empty;
    }
    char* dst = new char[strlen(src) + 1];
    strcpy(dst, src);
    return dst;
}

static int* dup_int_array(const int* src, int count, int capacity) {
    if (capacity <= 0 || src == nullptr) return nullptr;
    int* dst = new int[capacity];
    for (int i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
    return dst;
}

static void grow_int_array(int*& arr, int count, int& capacity, int newCap) {
    if (newCap <= capacity) return;
    int* next = new int[newCap];
    for (int i = 0; i < count; ++i) {
        next[i] = arr[i];
    }
    delete[] arr;
    arr = next;
    capacity = newCap;
}

static int contains_int(const int* arr, int count, int value) {
    for (int i = 0; i < count; ++i) {
        if (arr[i] == value) return 1;
    }
    return 0;
}

static int erase_int(int* arr, int& count, int value) {
    for (int i = 0; i < count; ++i) {
        if (arr[i] == value) {
            for (int j = i; j < count - 1; ++j) {
                arr[j] = arr[j + 1];
            }
            --count;
            return 1;
        }
    }
    return 0;
}

// --- Private resize helpers ---

void Manager::resizeTeam(int newCap) {
    grow_int_array(this->teamIDs, this->teamCount, this->teamCapacity, newCap);
}

void Manager::resizeManagedProjects(int newCap) {
    grow_int_array(this->managedProjectIDs, this->managedProjectCount,
                   this->managedProjectCapacity, newCap);
}

// --- Constructors & Destructor (Rule of Three) ---

Manager::Manager() : Employee() {
    this->department = dup_manager_cstr("General");
    this->managementAllowance = 0;
    this->teamIDs = nullptr;
    this->teamCount = 0;
    this->teamCapacity = 0;
    this->managedProjectIDs = nullptr;
    this->managedProjectCount = 0;
    this->managedProjectCapacity = 0;
}

Manager::Manager(int ID, const char name[], int salary,
                 const char department[], int managementAllowance)
    : Employee(ID, name, salary) {
    this->department = dup_manager_cstr(department);
    this->managementAllowance = managementAllowance;
    this->teamIDs = nullptr;
    this->teamCount = 0;
    this->teamCapacity = 0;
    this->managedProjectIDs = nullptr;
    this->managedProjectCount = 0;
    this->managedProjectCapacity = 0;
}

Manager::Manager(const Manager& other) : Employee(other) {
    this->department = dup_manager_cstr(other.department);
    this->managementAllowance = other.managementAllowance;

    this->teamCount = other.teamCount;
    this->teamCapacity = (other.teamCapacity > 0) ? other.teamCapacity : 0;
    this->teamIDs = dup_int_array(other.teamIDs, this->teamCount, this->teamCapacity);
    if (this->teamIDs == nullptr) {
        this->teamCount = 0;
        this->teamCapacity = 0;
    }

    this->managedProjectCount = other.managedProjectCount;
    this->managedProjectCapacity = (other.managedProjectCapacity > 0) ? other.managedProjectCapacity : 0;
    this->managedProjectIDs = dup_int_array(other.managedProjectIDs,
                                            this->managedProjectCount,
                                            this->managedProjectCapacity);
    if (this->managedProjectIDs == nullptr) {
        this->managedProjectCount = 0;
        this->managedProjectCapacity = 0;
    }
}

Manager& Manager::operator=(const Manager& other) {
    if (this == &other) return *this;

    Employee::operator=(other);

    char* newDept = dup_manager_cstr(other.department);

    int newTeamCap = (other.teamCapacity > 0) ? other.teamCapacity : 0;
    int newTeamCount = other.teamCount;
    int* newTeam = dup_int_array(other.teamIDs, newTeamCount, newTeamCap);
    if (newTeam == nullptr) {
        newTeamCap = 0;
        newTeamCount = 0;
    }

    int newProjCap = (other.managedProjectCapacity > 0) ? other.managedProjectCapacity : 0;
    int newProjCount = other.managedProjectCount;
    int* newProj = dup_int_array(other.managedProjectIDs, newProjCount, newProjCap);
    if (newProj == nullptr) {
        newProjCap = 0;
        newProjCount = 0;
    }

    delete[] this->department;
    delete[] this->teamIDs;
    delete[] this->managedProjectIDs;

    this->department = newDept;
    this->managementAllowance = other.managementAllowance;
    this->teamIDs = newTeam;
    this->teamCount = newTeamCount;
    this->teamCapacity = newTeamCap;
    this->managedProjectIDs = newProj;
    this->managedProjectCount = newProjCount;
    this->managedProjectCapacity = newProjCap;
    return *this;
}

Manager::~Manager() {
    delete[] this->department;
    delete[] this->teamIDs;
    delete[] this->managedProjectIDs;
    this->department = nullptr;
    this->teamIDs = nullptr;
    this->managedProjectIDs = nullptr;
    this->teamCount = 0;
    this->teamCapacity = 0;
    this->managedProjectCount = 0;
    this->managedProjectCapacity = 0;
}

// --- Polymorphic Overrides ---

Employee* Manager::clone() const {
    return new Manager(*this);
}

const char* Manager::getRole() const {
    return "Manager";
}

int Manager::isManager() const {
    return 1;
}

int Manager::calculateCompensation() const {
    return this->salary + this->managementAllowance;
}

void Manager::printDetails() const {
    int totalComp = calculateCompensation();
    cout << "[" << getRole() << " - " << this->department << "] ID : " << this->ID
         << " | Name : " << this->name
         << " | Salary : " << this->salary;
    if (totalComp != this->salary) {
        cout << " | Total Comp : " << totalComp;
    }
    if (this->departmentID >= 0) {
        cout << " | Dept ID : " << this->departmentID;
    }
    cout << " | Managed Projects : " << this->managedProjectCount
         << " | Direct Reports : " << this->teamCount << endl;
    if (this->num_of_projects > 0) {
        cout << "   Assigned Work:" << endl;
        print_projects();
    }
}

// --- Department & Allowance ---

const char* Manager::getDepartment() const {
    return this->department;
}

void Manager::setDepartment(const char* dept) {
    char* next = dup_manager_cstr(dept);
    delete[] this->department;
    this->department = next;
}

int Manager::getManagementAllowance() const {
    return this->managementAllowance;
}

void Manager::setManagementAllowance(int allowance) {
    this->managementAllowance = allowance;
}

// --- Team / Direct Reports Management ---

int Manager::hasTeamMember(int empId) const {
    return contains_int(this->teamIDs, this->teamCount, empId);
}

int Manager::addTeamMember(int empId) {
    if (empId == this->ID || hasTeamMember(empId) != 0) return 0;

    if (this->teamCount >= this->teamCapacity) {
        int nextCap = (this->teamCapacity > 0) ? (this->teamCapacity * 2) : 4;
        resizeTeam(nextCap);
    }
    this->teamIDs[this->teamCount] = empId;
    ++this->teamCount;
    return 1;
}

int Manager::removeTeamMember(int empId) {
    return erase_int(this->teamIDs, this->teamCount, empId);
}

int Manager::getTeamCount() const {
    return this->teamCount;
}

int Manager::getTeamMemberID(int index) const {
    if (this->teamIDs == nullptr || index < 0 || index >= this->teamCount) return -1;
    return this->teamIDs[index];
}

// --- Managed Projects Responsibility ---

int Manager::hasManagedProject(int projId) const {
    return contains_int(this->managedProjectIDs, this->managedProjectCount, projId);
}

int Manager::addManagedProject(int projId) {
    if (hasManagedProject(projId) != 0) return 0;

    if (this->managedProjectCount >= this->managedProjectCapacity) {
        int nextCap = (this->managedProjectCapacity > 0) ? (this->managedProjectCapacity * 2) : 4;
        resizeManagedProjects(nextCap);
    }
    this->managedProjectIDs[this->managedProjectCount] = projId;
    ++this->managedProjectCount;
    return 1;
}

int Manager::removeManagedProject(int projId) {
    return erase_int(this->managedProjectIDs, this->managedProjectCount, projId);
}

int Manager::getManagedProjectCount() const {
    return this->managedProjectCount;
}

int Manager::getManagedProjectID(int index) const {
    if (this->managedProjectIDs == nullptr || index < 0 || index >= this->managedProjectCount) {
        return -1;
    }
    return this->managedProjectIDs[index];
}
