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

// --- Private resize helpers ---

void Company::resizeStaff(int newCapacity) {
    if (newCapacity <= this->capacity) return;

    Employee** next = new Employee*[newCapacity];
    for (int i = 0; i < this->count; ++i) {
        next[i] = this->staff[i];
    }
    delete[] this->staff;
    this->staff = next;
    this->capacity = newCapacity;
}

void Company::resizeProjects(int newCapacity) {
    if (newCapacity <= this->projectCapacity) return;

    Project* next = new Project[newCapacity];
    for (int i = 0; i < this->projectCount; ++i) {
        next[i] = this->projects[i];
    }
    delete[] this->projects;
    this->projects = next;
    this->projectCapacity = newCapacity;
}

// --- Constructors & Destructor (Rule of Three) ---

Company::Company(const char* name) {
    this->companyName = dup_cstr(name);
    this->capacity = 4;
    this->count = 0;
    this->staff = new Employee*[this->capacity];

    this->projectCapacity = 4;
    this->projectCount = 0;
    this->projects = new Project[this->projectCapacity];
}

Company::Company(const Company& other) {
    this->companyName = dup_cstr(other.companyName);
    this->capacity = (other.capacity > 0) ? other.capacity : 4;
    this->count = other.count;
    this->staff = new Employee*[this->capacity];
    for (int i = 0; i < this->count; ++i) {
        this->staff[i] = other.staff[i]->clone(); // Polymorphic deep clone
    }

    this->projectCapacity = (other.projectCapacity > 0) ? other.projectCapacity : 4;
    this->projectCount = other.projectCount;
    this->projects = new Project[this->projectCapacity];
    for (int i = 0; i < this->projectCount; ++i) {
        this->projects[i] = other.projects[i];
    }
}

Company& Company::operator=(const Company& other) {
    if (this == &other) return *this;

    char* newName = dup_cstr(other.companyName);

    int newCap = (other.capacity > 0) ? other.capacity : 4;
    Employee** newStaff = new Employee*[newCap];
    for (int i = 0; i < other.count; ++i) {
        newStaff[i] = other.staff[i]->clone();
    }

    int newProjCap = (other.projectCapacity > 0) ? other.projectCapacity : 4;
    Project* newProjects = new Project[newProjCap];
    for (int i = 0; i < other.projectCount; ++i) {
        newProjects[i] = other.projects[i];
    }

    for (int i = 0; i < this->count; ++i) {
        delete this->staff[i];
    }
    delete[] this->staff;
    delete[] this->projects;
    delete[] this->companyName;

    this->companyName = newName;
    this->staff = newStaff;
    this->count = other.count;
    this->capacity = newCap;
    this->projects = newProjects;
    this->projectCount = other.projectCount;
    this->projectCapacity = newProjCap;
    return *this;
}

Company::~Company() {
    delete[] this->companyName;
    this->companyName = nullptr;

    for (int i = 0; i < this->count; ++i) {
        delete this->staff[i];
    }
    delete[] this->staff;
    this->staff = nullptr;
    this->count = 0;
    this->capacity = 0;

    delete[] this->projects;
    this->projects = nullptr;
    this->projectCount = 0;
    this->projectCapacity = 0;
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

int Company::getManagerCount() const {
    int total = 0;
    for (int i = 0; i < this->count; ++i) {
        if (this->staff[i]->isManager() != 0) {
            ++total;
        }
    }
    return total;
}

// --- Staff Read / Search Accessors ---

const Employee* Company::getEmployeeAt(int index) const {
    if (index < 0 || index >= this->count) return nullptr;
    return this->staff[index];
}

Employee* Company::getEmployeeAt(int index) {
    if (index < 0 || index >= this->count) return nullptr;
    return this->staff[index];
}

const Manager* Company::getManagerByID(int id) const {
    int idx = findIndexByID(id);
    if (idx == -1 || this->staff[idx]->isManager() == 0) return nullptr;
    return static_cast<const Manager*>(this->staff[idx]);
}

Manager* Company::getManagerByID(int id) {
    int idx = findIndexByID(id);
    if (idx == -1 || this->staff[idx]->isManager() == 0) return nullptr;
    return static_cast<Manager*>(this->staff[idx]);
}

int Company::findIndexByID(int id) const {
    for (int i = 0; i < this->count; ++i) {
        if (this->staff[i]->getID() == id) {
            return i;
        }
    }
    return -1;
}

int Company::findIndexByName(const char* query, int startIndex) const {
    if (query == nullptr || query[0] == '\0' || startIndex < 0) return -1;
    for (int i = startIndex; i < this->count; ++i) {
        if (contains_case_insensitive(this->staff[i]->getName(), query) != 0) {
            return i;
        }
    }
    return -1;
}

// --- Staff CRUD & Operator-Based Updates ---

int Company::addEmployee(const Employee& emp) {
    if (findIndexByID(emp.getID()) != -1) {
        return 0; // Reject duplicate ID
    }
    if (this->count >= this->capacity) {
        resizeStaff(this->capacity * 2);
    }
    this->staff[this->count] = emp.clone(); // Preserves Manager or Employee dynamic type
    ++this->count;
    return 1;
}

int Company::addManager(const Manager& mgr) {
    return addEmployee(mgr);
}

int Company::removeEmployeeByID(int id) {
    int idx = findIndexByID(id);
    if (idx == -1) return 0;

    // 1. If this person had a supervising Manager, remove them from that Manager's team
    int supId = this->staff[idx]->getManagerID();
    if (supId >= 0) {
        Manager* sup = getManagerByID(supId);
        if (sup != nullptr) {
            sup->removeTeamMember(id);
        }
    }

    // 2. If this person is a Manager, clear references from subordinates and managed projects
    if (this->staff[idx]->isManager() != 0) {
        for (int i = 0; i < this->count; ++i) {
            if (i != idx && this->staff[i]->getManagerID() == id) {
                this->staff[i]->setManagerID(-1);
            }
        }
        for (int p = 0; p < this->projectCount; ++p) {
            if (this->projects[p].getManagerID() == id) {
                this->projects[p].clearManager();
            }
        }
    }

    // 3. Remove this person from all Company project member lists
    for (int p = 0; p < this->projectCount; ++p) {
        this->projects[p].removeMember(id);
    }

    // 4. Delete polymorphic object and compact pointer array
    delete this->staff[idx];
    for (int i = idx; i < this->count - 1; ++i) {
        this->staff[i] = this->staff[i + 1];
    }
    --this->count;
    return 1;
}

int Company::updateEmployee(int id, const char* newName, int newSalary) {
    int idx = findIndexByID(id);
    if (idx == -1) return 0;

    if (newName != nullptr && newName[0] != '\0') {
        this->staff[idx]->setName(newName);
    }
    this->staff[idx]->setSalary(newSalary);
    return 1;
}

int Company::updateManagerDepartment(int mgrId, const char* newDept) {
    Manager* mgr = getManagerByID(mgrId);
    if (mgr == nullptr || newDept == nullptr || newDept[0] == '\0') return 0;
    mgr->setDepartment(newDept);
    return 1;
}

int Company::giveBonus(int id, int bonus) {
    int idx = findIndexByID(id);
    if (idx == -1) return 0;

    // Uses Employee friend operator+ without slicing derived Manager state
    Employee updated = bonus + *this->staff[idx];
    this->staff[idx]->setSalary(updated.getSalary());
    return 1;
}

int Company::incrementSalary(int id) {
    int idx = findIndexByID(id);
    if (idx == -1) return 0;

    ++(*this->staff[idx]); // In-place prefix operator++
    return 1;
}

int Company::addNamePrefix(int id, const char* prefix) {
    int idx = findIndexByID(id);
    if (idx == -1 || prefix == nullptr) return 0;

    Employee updated = prefix + *this->staff[idx];
    this->staff[idx]->setName(updated.getName());
    return 1;
}

int Company::addNameSuffix(int id, const char* suffix) {
    int idx = findIndexByID(id);
    if (idx == -1 || suffix == nullptr) return 0;

    Employee updated = *this->staff[idx] + suffix;
    this->staff[idx]->setName(updated.getName());
    return 1;
}

// --- Company-Controlled Project Catalog & Assignments ---

int Company::getProjectCount() const {
    return this->projectCount;
}

const Project* Company::getProjectAt(int index) const {
    if (index < 0 || index >= this->projectCount) return nullptr;
    return &this->projects[index];
}

Project* Company::getProjectAt(int index) {
    if (index < 0 || index >= this->projectCount) return nullptr;
    return &this->projects[index];
}

int Company::findProjectIndexByID(int projId) const {
    for (int i = 0; i < this->projectCount; ++i) {
        if (this->projects[i].getID() == projId) return i;
    }
    return -1;
}

int Company::addProject(const Project& proj) {
    if (findProjectIndexByID(proj.getID()) != -1) {
        return 0; // Reject duplicate project ID
    }
    if (this->projectCount >= this->projectCapacity) {
        resizeProjects(this->projectCapacity * 2);
    }
    this->projects[this->projectCount] = proj;
    ++this->projectCount;
    return 1;
}

int Company::updateProject(int projId, const char* name, const char* location, int budget) {
    int pIdx = findProjectIndexByID(projId);
    if (pIdx == -1) return 0;

    this->projects[pIdx].set(projId, name, location, budget);

    // Keep synced copies on all assigned staff members up to date
    for (int i = 0; i < this->count; ++i) {
        this->staff[i]->update_project_by_id(projId, name, location, budget);
    }
    return 1;
}

int Company::removeProjectByID(int projId) {
    int pIdx = findProjectIndexByID(projId);
    if (pIdx == -1) return 0;

    // Detach from responsible Manager if assigned
    int mgrId = this->projects[pIdx].getManagerID();
    if (mgrId >= 0) {
        Manager* mgr = getManagerByID(mgrId);
        if (mgr != nullptr) {
            mgr->removeManagedProject(projId);
        }
    }

    // Remove synced project from every staff member
    for (int i = 0; i < this->count; ++i) {
        this->staff[i]->remove_project_by_id(projId);
    }

    // Compact catalog array
    for (int i = pIdx; i < this->projectCount - 1; ++i) {
        this->projects[i] = this->projects[i + 1];
    }
    --this->projectCount;
    return 1;
}

int Company::assignProjectManager(int projId, int mgrId) {
    int pIdx = findProjectIndexByID(projId);
    Manager* newMgr = getManagerByID(mgrId);
    if (pIdx == -1 || newMgr == nullptr) return 0;

    int oldMgrId = this->projects[pIdx].getManagerID();
    if (oldMgrId >= 0 && oldMgrId != mgrId) {
        Manager* oldMgr = getManagerByID(oldMgrId);
        if (oldMgr != nullptr) {
            oldMgr->removeManagedProject(projId);
        }
    }

    this->projects[pIdx].setManagerID(mgrId);
    newMgr->addManagedProject(projId);
    return 1;
}

int Company::assignProjectToEmployee(int projId, int empId) {
    int pIdx = findProjectIndexByID(projId);
    int eIdx = findIndexByID(empId);
    if (pIdx == -1 || eIdx == -1) return 0;

    this->projects[pIdx].addMember(empId);
    if (this->staff[eIdx]->has_project(projId) == 0) {
        this->staff[eIdx]->add_project(projId,
                                       this->projects[pIdx].getName(),
                                       this->projects[pIdx].getLocation(),
                                       this->projects[pIdx].getBudget());
    }
    return 1;
}

int Company::removeEmployeeFromProject(int projId, int empId) {
    int pIdx = findProjectIndexByID(projId);
    int eIdx = findIndexByID(empId);
    if (pIdx == -1 || eIdx == -1) return 0;

    int removedMember = this->projects[pIdx].removeMember(empId);
    int removedCopy = this->staff[eIdx]->remove_project_by_id(projId);
    return (removedMember != 0 || removedCopy != 0) ? 1 : 0;
}

int Company::addProjectToEmployee(int empId, int projId, const char* projName, const char* projLoc) {
    int eIdx = findIndexByID(empId);
    if (eIdx == -1) return 0;

    if (findProjectIndexByID(projId) == -1) {
        addProject(Project(projId, projName, projLoc, 0));
    }
    return assignProjectToEmployee(projId, empId);
}

int Company::updateEmployeeProject(int empId, int projIndex, int projId, const char* projName, const char* projLoc) {
    int idx = findIndexByID(empId);
    if (idx == -1) return 0;
    if (projIndex < 0 || projIndex >= this->staff[idx]->get_num_of_projects()) return 0;

    int budget = this->staff[idx]->get_project_budget(projIndex);
    this->staff[idx]->set_project(projIndex, projId, projName, projLoc, budget);

    int pIdx = findProjectIndexByID(projId);
    if (pIdx != -1) {
        this->projects[pIdx].set(projId, projName, projLoc, this->projects[pIdx].getBudget());
    }
    return 1;
}

// --- Manager <-> Employee Hierarchy ---

int Company::assignEmployeeToManager(int empId, int mgrId) {
    if (empId == mgrId) return 0;

    int eIdx = findIndexByID(empId);
    Manager* newMgr = getManagerByID(mgrId);
    if (eIdx == -1 || newMgr == nullptr) return 0;

    int oldMgrId = this->staff[eIdx]->getManagerID();
    if (oldMgrId >= 0 && oldMgrId != mgrId) {
        Manager* oldMgr = getManagerByID(oldMgrId);
        if (oldMgr != nullptr) {
            oldMgr->removeTeamMember(empId);
        }
    }

    this->staff[eIdx]->setManagerID(mgrId);
    newMgr->addTeamMember(empId);
    return 1;
}

int Company::unassignEmployeeFromManager(int empId) {
    int eIdx = findIndexByID(empId);
    if (eIdx == -1) return 0;

    int mgrId = this->staff[eIdx]->getManagerID();
    if (mgrId >= 0) {
        Manager* mgr = getManagerByID(mgrId);
        if (mgr != nullptr) {
            mgr->removeTeamMember(empId);
        }
    }
    this->staff[eIdx]->setManagerID(-1);
    return 1;
}

// --- Analytics & Sample Data ---

int Company::getTotalPayroll() const {
    if (this->count <= 0) return 0;

    int* salaries = new int[this->count];
    for (int i = 0; i < this->count; ++i) {
        salaries[i] = this->staff[i]->getSalary();
    }
    int total = total_salaries(salaries, this->count);
    delete[] salaries;
    return total;
}

int Company::getTotalProjects() const {
    int total = 0;
    for (int i = 0; i < this->count; ++i) {
        total += this->staff[i]->get_num_of_projects();
    }
    return total;
}

int Company::getTopPerformerIndex() const {
    if (this->count <= 0) return -1;

    int best = 0;
    for (int i = 1; i < this->count; ++i) {
        if ((*this->staff[i] > *this->staff[best]) != 0) {
            best = i;
        }
    }
    return best;
}

void Company::seedSampleData() {
    // 1. Managers
    addManager(Manager(101, "Mohamed Yasser", 22000, "Software Engineering"));
    addManager(Manager(102, "Laila Mansour", 24000, "Cloud & Data"));

    // 2. Employees
    addEmployee(Employee(201, "Sara Ahmed", 15000));
    addEmployee(Employee(202, "Omar Hassan", 15000));
    addEmployee(Employee(203, "Nadia Adel", 14000));

    // 3. Team Hierarchy (Employees working under Managers)
    assignEmployeeToManager(201, 101);
    assignEmployeeToManager(202, 101);
    assignEmployeeToManager(203, 102);

    // 4. Company-owned Projects + Manager Responsibility + Employee Assignments
    addProject(Project(1, "Payroll Engine", "Cairo", 50000));
    addProject(Project(2, "HR Portal", "Alexandria", 35000));
    addProject(Project(3, "Analytics Core", "Giza", 60000));

    assignProjectManager(1, 101);
    assignProjectManager(2, 101);
    assignProjectManager(3, 102);

    assignProjectToEmployee(1, 201);
    assignProjectToEmployee(1, 202);
    assignProjectToEmployee(2, 201);
    assignProjectToEmployee(3, 202);
    assignProjectToEmployee(3, 203);
}
