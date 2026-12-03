#include <iostream>
#include <cstring>
#include "Department.h"

using namespace std;

// --- Internal helper ---

static char* dup_dept_cstr(const char* src, const char* fallback) {
    const char* value = (src != nullptr) ? src : fallback;
    char* dst = new char[strlen(value) + 1];
    strcpy(dst, value);
    return dst;
}

// --- Private resize helper ---

void Department::resizeMembers(int newCap) {
    if (newCap <= this->memberCapacity) return;

    int* next = new int[newCap];
    for (int i = 0; i < this->memberCount; ++i) {
        next[i] = this->memberIDs[i];
    }
    delete[] this->memberIDs;
    this->memberIDs = next;
    this->memberCapacity = newCap;
}

// --- Constructors & Destructor (Rule of Three) ---

Department::Department() {
    this->ID = 0;
    this->name = dup_dept_cstr("", "");
    this->roleType = dup_dept_cstr("General", "General");
    this->managerID = -1;
    this->memberIDs = nullptr;
    this->memberCount = 0;
    this->memberCapacity = 0;
}

Department::Department(int id, const char* name, const char* roleType) {
    this->ID = id;
    this->name = dup_dept_cstr(name, "");
    this->roleType = dup_dept_cstr(roleType, "General");
    this->managerID = -1;
    this->memberIDs = nullptr;
    this->memberCount = 0;
    this->memberCapacity = 0;
}

Department::Department(const Department& other) {
    this->ID = other.ID;
    this->name = dup_dept_cstr(other.name, "");
    this->roleType = dup_dept_cstr(other.roleType, "General");
    this->managerID = other.managerID;
    this->memberCount = other.memberCount;
    this->memberCapacity = (other.memberCapacity > 0) ? other.memberCapacity : 0;

    if (this->memberCapacity > 0 && other.memberIDs != nullptr) {
        this->memberIDs = new int[this->memberCapacity];
        for (int i = 0; i < this->memberCount; ++i) {
            this->memberIDs[i] = other.memberIDs[i];
        }
    } else {
        this->memberIDs = nullptr;
        this->memberCount = 0;
        this->memberCapacity = 0;
    }
}

Department& Department::operator=(const Department& other) {
    if (this == &other) return *this;

    char* newName = dup_dept_cstr(other.name, "");
    char* newRole = dup_dept_cstr(other.roleType, "General");
    int newCap = (other.memberCapacity > 0) ? other.memberCapacity : 0;
    int newCount = other.memberCount;
    int* newMembers = nullptr;

    if (newCap > 0 && other.memberIDs != nullptr) {
        newMembers = new int[newCap];
        for (int i = 0; i < newCount; ++i) {
            newMembers[i] = other.memberIDs[i];
        }
    } else {
        newCap = 0;
        newCount = 0;
    }

    delete[] this->name;
    delete[] this->roleType;
    delete[] this->memberIDs;

    this->ID = other.ID;
    this->name = newName;
    this->roleType = newRole;
    this->managerID = other.managerID;
    this->memberIDs = newMembers;
    this->memberCount = newCount;
    this->memberCapacity = newCap;
    return *this;
}

Department::~Department() {
    delete[] this->name;
    delete[] this->roleType;
    delete[] this->memberIDs;
    this->name = nullptr;
    this->roleType = nullptr;
    this->memberIDs = nullptr;
    this->memberCount = 0;
    this->memberCapacity = 0;
}

// --- Getters ---

int Department::getID() const {
    return this->ID;
}

const char* Department::getName() const {
    return this->name;
}

const char* Department::getRoleType() const {
    return this->roleType;
}

int Department::getManagerID() const {
    return this->managerID;
}

int Department::getMemberCount() const {
    return this->memberCount;
}

int Department::getMemberID(int index) const {
    if (this->memberIDs == nullptr || index < 0 || index >= this->memberCount) return -1;
    return this->memberIDs[index];
}

// --- Setters ---

void Department::setID(int id) {
    this->ID = id;
}

void Department::setName(const char* name) {
    char* next = dup_dept_cstr(name, "");
    delete[] this->name;
    this->name = next;
}

void Department::setRoleType(const char* roleType) {
    char* next = dup_dept_cstr(roleType, "General");
    delete[] this->roleType;
    this->roleType = next;
}

void Department::setManagerID(int mgrId) {
    this->managerID = mgrId;
}

void Department::clearManager() {
    this->managerID = -1;
}

// --- Member Management ---

int Department::hasMember(int empId) const {
    for (int i = 0; i < this->memberCount; ++i) {
        if (this->memberIDs[i] == empId) return 1;
    }
    return 0;
}

int Department::addMember(int empId) {
    if (hasMember(empId) != 0) return 0;

    if (this->memberCount >= this->memberCapacity) {
        int nextCap = (this->memberCapacity > 0) ? (this->memberCapacity * 2) : 4;
        resizeMembers(nextCap);
    }
    this->memberIDs[this->memberCount] = empId;
    ++this->memberCount;
    return 1;
}

int Department::removeMember(int empId) {
    for (int i = 0; i < this->memberCount; ++i) {
        if (this->memberIDs[i] == empId) {
            for (int j = i; j < this->memberCount - 1; ++j) {
                this->memberIDs[j] = this->memberIDs[j + 1];
            }
            --this->memberCount;
            return 1;
        }
    }
    return 0;
}

// --- Operators & Display ---

int Department::operator==(const Department& other) const {
    return (this->ID == other.ID &&
            strcmp(this->name, other.name) == 0 &&
            strcmp(this->roleType, other.roleType) == 0) ? 1 : 0;
}

int Department::operator!=(const Department& other) const {
    return (*this == other) ? 0 : 1;
}

void Department::print() const {
    cout << "[Dept #" << this->ID << "] " << this->name
         << " | Role Type: " << this->roleType
         << " | Manager ID: " << this->managerID
         << " | Members: " << this->memberCount << endl;
}
