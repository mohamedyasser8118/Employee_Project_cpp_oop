#include <cstring>
#include <cctype>
#include "Company.h"

// --- Internal helpers ---

static char* dup_cstr(const char* src) {
    if (src == nullptr) {
        char* empty = new char[1];
        empty[0] = '\0';
        return empty;
    }
    char* dst = new char[strlen(src) + 1];
    strcpy(dst, src);
    return dst;
}

static int contains_case_insensitive(const char* haystack, const char* needle) {
    if (haystack == nullptr || needle == nullptr || needle[0] == '\0') return 0;

    int hLen = static_cast<int>(strlen(haystack));
    int nLen = static_cast<int>(strlen(needle));
    if (nLen > hLen) return 0;

    for (int i = 0; i <= hLen - nLen; ++i) {
        int matched = 1;
        for (int j = 0; j < nLen; ++j) {
            char a = static_cast<char>(tolower(static_cast<unsigned char>(haystack[i + j])));
            char b = static_cast<char>(tolower(static_cast<unsigned char>(needle[j])));
            if (a != b) {
                matched = 0;
                break;
            }
        }
        if (matched != 0) return 1;
    }
    return 0;
}

// --- Private resize helper ---

void Company::resize(int newCapacity) {
    if (newCapacity <= this->capacity) return;

    Employee* next = new Employee[newCapacity];
    for (int i = 0; i < this->count; ++i) {
        next[i] = this->employees[i];
    }
    delete[] this->employees;
    this->employees = next;
    this->capacity = newCapacity;
}

// --- Constructors & Destructor (Rule of Three) ---

Company::Company(const char* name) {
    this->companyName = dup_cstr(name);
    this->capacity = 4;
    this->count = 0;
    this->employees = new Employee[this->capacity];
}

Company::Company(const Company& other) {
    this->companyName = dup_cstr(other.companyName);
    this->capacity = (other.capacity > 0) ? other.capacity : 4;
    this->count = other.count;
    this->employees = new Employee[this->capacity];
    for (int i = 0; i < this->count; ++i) {
        this->employees[i] = other.employees[i];
    }
}

Company& Company::operator=(const Company& other) {
    if (this == &other) return *this;

    char* newName = dup_cstr(other.companyName);
    int newCap = (other.capacity > 0) ? other.capacity : 4;
    Employee* newEmployees = new Employee[newCap];
    for (int i = 0; i < other.count; ++i) {
        newEmployees[i] = other.employees[i];
    }

    delete[] this->companyName;
    delete[] this->employees;

    this->companyName = newName;
    this->employees = newEmployees;
    this->count = other.count;
    this->capacity = newCap;
    return *this;
}

Company::~Company() {
    delete[] this->companyName;
    this->companyName = nullptr;
    delete[] this->employees;
    this->employees = nullptr;
    this->count = 0;
    this->capacity = 0;
}

// --- Company Metadata ---

const char* Company::getCompanyName() const {
    return this->companyName;
}

void Company::setCompanyName(const char* name) {
    char* next = dup_cstr(name);
    delete[] this->companyName;
    this->companyName = next;
}

int Company::getEmployeeCount() const {
    return this->count;
}

// --- Read / Search Accessors ---

const Employee* Company::getEmployeeAt(int index) const {
    if (index < 0 || index >= this->count) return nullptr;
    return &this->employees[index];
}

Employee* Company::getEmployeeAt(int index) {
    if (index < 0 || index >= this->count) return nullptr;
    return &this->employees[index];
}

int Company::findIndexByID(int id) const {
    for (int i = 0; i < this->count; ++i) {
        if (this->employees[i].getID() == id) {
            return i;
        }
    }
    return -1;
}

int Company::findIndexByName(const char* query, int startIndex) const {
    if (query == nullptr || query[0] == '\0' || startIndex < 0) return -1;
    for (int i = startIndex; i < this->count; ++i) {
        if (contains_case_insensitive(this->employees[i].getName(), query) != 0) {
            return i;
        }
    }
    return -1;
}

// --- CRUD & Employee Operations ---

int Company::addEmployee(const Employee& emp) {
    if (findIndexByID(emp.getID()) != -1) {
        return 0; // Reject duplicate ID
    }
    if (this->count >= this->capacity) {
        resize(this->capacity * 2);
    }
    this->employees[this->count] = emp;
    ++this->count;
    return 1;
}

int Company::removeEmployeeByID(int id) {
    int idx = findIndexByID(id);
    if (idx == -1) return 0;

    for (int i = idx; i < this->count - 1; ++i) {
        this->employees[i] = this->employees[i + 1];
    }
    --this->count;
    return 1;
}

int Company::updateEmployee(int id, const char* newName, int newSalary) {
    int idx = findIndexByID(id);
    if (idx == -1) return 0;

    if (newName != nullptr && newName[0] != '\0') {
        this->employees[idx].setName(newName);
    }
    this->employees[idx].setSalary(newSalary);
    return 1;
}

int Company::giveBonus(int id, int bonus) {
    int idx = findIndexByID(id);
    if (idx == -1) return 0;

    this->employees[idx] = bonus + this->employees[idx]; // Uses friend operator+
    return 1;
}

int Company::incrementSalary(int id) {
    int idx = findIndexByID(id);
    if (idx == -1) return 0;

    ++this->employees[idx]; // Uses prefix operator++
    return 1;
}

int Company::addNamePrefix(int id, const char* prefix) {
    int idx = findIndexByID(id);
    if (idx == -1 || prefix == nullptr) return 0;

    this->employees[idx] = prefix + this->employees[idx]; // Uses friend operator+
    return 1;
}

int Company::addNameSuffix(int id, const char* suffix) {
    int idx = findIndexByID(id);
    if (idx == -1 || suffix == nullptr) return 0;

    this->employees[idx] = this->employees[idx] + suffix; // Uses member operator+
    return 1;
}

// --- Project Operations ---

int Company::addProjectToEmployee(int empId, int projId, const char* projName, const char* projLoc) {
    int idx = findIndexByID(empId);
    if (idx == -1) return 0;

    this->employees[idx].add_project(projId, projName, projLoc);
    return 1;
}

int Company::updateEmployeeProject(int empId, int projIndex, int projId, const char* projName, const char* projLoc) {
    int idx = findIndexByID(empId);
    if (idx == -1) return 0;
    if (projIndex < 0 || projIndex >= this->employees[idx].get_num_of_projects()) return 0;

    this->employees[idx].set_project(projIndex, projId, projName, projLoc);
    return 1;
}

// --- Analytics & Sample Data ---

int Company::getTotalPayroll() const {
    if (this->count <= 0) return 0;

    int* salaries = new int[this->count];
    for (int i = 0; i < this->count; ++i) {
        salaries[i] = this->employees[i].getSalary();
    }
    int total = total_salaries(salaries, this->count);
    delete[] salaries;
    return total;
}

int Company::getTotalProjects() const {
    int total = 0;
    for (int i = 0; i < this->count; ++i) {
        total += this->employees[i].get_num_of_projects();
    }
    return total;
}

int Company::getTopPerformerIndex() const {
    if (this->count <= 0) return -1;

    int best = 0;
    for (int i = 1; i < this->count; ++i) {
        if ((this->employees[i] > this->employees[best]) != 0) {
            best = i;
        }
    }
    return best;
}

void Company::seedSampleData() {
    Employee e1(101, "Mohamed Yasser", 12000);
    e1.add_project(1, "Payroll Engine", "Cairo");
    e1.add_project(2, "HR Portal", "Alexandria");

    Employee e2(102, "Sara Ahmed", 15000);
    e2.add_project(3, "Cloud Gateway", "Giza");

    Employee e3(103, "Omar Hassan", 15000);
    e3.add_project(4, "Analytics Core", "Cairo");
    e3.add_project(5, "Mobile Sync", "Remote");

    addEmployee(e1);
    addEmployee(e2);
    addEmployee(e3);
}
