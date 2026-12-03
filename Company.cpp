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

static int equals_case_insensitive(const char* a, const char* b) {
    if (a == nullptr || b == nullptr) return 0;
    while (*a != '\0' && *b != '\0') {
        char ca = static_cast<char>(tolower(static_cast<unsigned char>(*a)));
        char cb = static_cast<char>(tolower(static_cast<unsigned char>(*b)));
        if (ca != cb) return 0;
        ++a;
        ++b;
    }
    return (*a == '\0' && *b == '\0') ? 1 : 0;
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

void Company::resizeDepartments(int newCapacity) {
    if (newCapacity <= this->departmentCapacity) return;

    Department* next = new Department[newCapacity];
    for (int i = 0; i < this->departmentCount; ++i) {
        next[i] = this->departments[i];
    }
    delete[] this->departments;
    this->departments = next;
    this->departmentCapacity = newCapacity;
}

// --- Constructors & Destructor (Rule of Three) ---

Company::Company(const char* name) {
    this->companyName = dup_cstr(name);
    this->capacity = 8;
    this->count = 0;
    this->staff = new Employee*[this->capacity];

    this->projectCapacity = 4;
    this->projectCount = 0;
    this->projects = new Project[this->projectCapacity];

    this->departmentCapacity = 4;
    this->departmentCount = 0;
    this->departments = new Department[this->departmentCapacity];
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

    this->departmentCapacity = (other.departmentCapacity > 0) ? other.departmentCapacity : 4;
    this->departmentCount = other.departmentCount;
    this->departments = new Department[this->departmentCapacity];
    for (int i = 0; i < this->departmentCount; ++i) {
        this->departments[i] = other.departments[i];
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

    int newDeptCap = (other.departmentCapacity > 0) ? other.departmentCapacity : 4;
    Department* newDepts = new Department[newDeptCap];
    for (int i = 0; i < other.departmentCount; ++i) {
        newDepts[i] = other.departments[i];
    }

    for (int i = 0; i < this->count; ++i) {
        delete this->staff[i];
    }
    delete[] this->staff;
    delete[] this->projects;
    delete[] this->departments;
    delete[] this->companyName;

    this->companyName = newName;
    this->staff = newStaff;
    this->count = other.count;
    this->capacity = newCap;
    this->projects = newProjects;
    this->projectCount = other.projectCount;
    this->projectCapacity = newProjCap;
    this->departments = newDepts;
    this->departmentCount = other.departmentCount;
    this->departmentCapacity = newDeptCap;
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

    delete[] this->departments;
    this->departments = nullptr;
    this->departmentCount = 0;
    this->departmentCapacity = 0;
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

int Company::getProjectManagerCount() const {
    int total = 0;
    for (int i = 0; i < this->count; ++i) {
        if (this->staff[i]->isProjectManager() != 0) {
            ++total;
        }
    }
    return total;
}

int Company::getStaffCountByRole(const char* role) const {
    if (role == nullptr) return 0;
    int total = 0;
    for (int i = 0; i < this->count; ++i) {
        if (equals_case_insensitive(this->staff[i]->getRole(), role) != 0) {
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

const ProjectManager* Company::getProjectManagerByID(int id) const {
    int idx = findIndexByID(id);
    if (idx == -1 || this->staff[idx]->isProjectManager() == 0) return nullptr;
    return static_cast<const ProjectManager*>(this->staff[idx]);
}

ProjectManager* Company::getProjectManagerByID(int id) {
    int idx = findIndexByID(id);
    if (idx == -1 || this->staff[idx]->isProjectManager() == 0) return nullptr;
    return static_cast<ProjectManager*>(this->staff[idx]);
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
    this->staff[this->count] = emp.clone(); // Preserves exact derived role
    ++this->count;
    return 1;
}

int Company::addManager(const Manager& mgr) {
    return addEmployee(mgr);
}

int Company::addStaffToPartition(const Employee& emp) {
    if (addEmployee(emp) == 0) return 0;

    int dIdx = findDepartmentIndexByRole(emp.getRole());
    if (dIdx != -1) {
        assignEmployeeToDepartment(emp.getID(), this->departments[dIdx].getID());
    }
    return 1;
}

int Company::removeEmployeeByID(int id) {
    int idx = findIndexByID(id);
    if (idx == -1) return 0;

    // 1. Detach from supervising Manager if assigned
    int supId = this->staff[idx]->getManagerID();
    if (supId >= 0) {
        Manager* sup = getManagerByID(supId);
        if (sup != nullptr) {
            sup->removeTeamMember(id);
        }
    }

    // 2. If Manager, clear managerID from subordinates and managed projects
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

    // 3. Remove from all Project member lists
    for (int p = 0; p < this->projectCount; ++p) {
        this->projects[p].removeMember(id);
    }

    // 4. Remove from all Department partitions (and clear dept manager if needed)
    for (int d = 0; d < this->departmentCount; ++d) {
        this->departments[d].removeMember(id);
        if (this->departments[d].getManagerID() == id) {
            this->departments[d].clearManager();
        }
    }

    // 5. Delete polymorphic staff object and compact array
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

    Employee updated = bonus + *this->staff[idx];
    this->staff[idx]->setSalary(updated.getSalary());
    return 1;
}

int Company::incrementSalary(int id) {
    int idx = findIndexByID(id);
    if (idx == -1) return 0;

    ++(*this->staff[idx]);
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

// --- Department Partition Management ---

int Company::getDepartmentCount() const {
    return this->departmentCount;
}

const Department* Company::getDepartmentAt(int index) const {
    if (index < 0 || index >= this->departmentCount) return nullptr;
    return &this->departments[index];
}

Department* Company::getDepartmentAt(int index) {
    if (index < 0 || index >= this->departmentCount) return nullptr;
    return &this->departments[index];
}

int Company::findDepartmentIndexByID(int deptId) const {
    for (int i = 0; i < this->departmentCount; ++i) {
        if (this->departments[i].getID() == deptId) return i;
    }
    return -1;
}

int Company::findDepartmentIndexByRole(const char* roleType) const {
    if (roleType == nullptr || roleType[0] == '\0') return -1;
    for (int i = 0; i < this->departmentCount; ++i) {
        if (equals_case_insensitive(this->departments[i].getRoleType(), roleType) != 0) {
            return i;
        }
    }
    return -1;
}

int Company::addDepartment(const Department& dept) {
    if (findDepartmentIndexByID(dept.getID()) != -1) return 0;

    if (this->departmentCount >= this->departmentCapacity) {
        resizeDepartments(this->departmentCapacity * 2);
    }
    this->departments[this->departmentCount] = dept;
    ++this->departmentCount;
    return 1;
}

int Company::removeDepartmentByID(int deptId) {
    int dIdx = findDepartmentIndexByID(deptId);
    if (dIdx == -1) return 0;

    for (int i = 0; i < this->count; ++i) {
        if (this->staff[i]->getDepartmentID() == deptId) {
            this->staff[i]->setDepartmentID(-1);
        }
    }

    for (int i = dIdx; i < this->departmentCount - 1; ++i) {
        this->departments[i] = this->departments[i + 1];
    }
    --this->departmentCount;
    return 1;
}

int Company::assignDepartmentManager(int deptId, int mgrId) {
    int dIdx = findDepartmentIndexByID(deptId);
    Manager* mgr = getManagerByID(mgrId);
    if (dIdx == -1 || mgr == nullptr) return 0;

    int prevMgrId = this->departments[dIdx].getManagerID();
    if (prevMgrId >= 0 && prevMgrId != mgrId) {
        Manager* prevMgr = getManagerByID(prevMgrId);
        if (prevMgr != nullptr && prevMgr->getDepartmentID() == deptId) {
            prevMgr->setDepartmentID(-1);
        }
    }

    this->departments[dIdx].setManagerID(mgrId);
    mgr->setDepartment(this->departments[dIdx].getName());
    mgr->setDepartmentID(deptId);

    // Link existing members of this department partition under this manager
    int mCount = this->departments[dIdx].getMemberCount();
    for (int i = 0; i < mCount; ++i) {
        int empId = this->departments[dIdx].getMemberID(i);
        if (empId != mgrId) {
            assignEmployeeToManager(empId, mgrId);
        }
    }
    return 1;
}

int Company::assignEmployeeToDepartment(int empId, int deptId) {
    int eIdx = findIndexByID(empId);
    int dIdx = findDepartmentIndexByID(deptId);
    if (eIdx == -1 || dIdx == -1) return 0;

    int oldDeptId = this->staff[eIdx]->getDepartmentID();
    if (oldDeptId >= 0 && oldDeptId != deptId) {
        int oldIdx = findDepartmentIndexByID(oldDeptId);
        if (oldIdx != -1) {
            this->departments[oldIdx].removeMember(empId);
        }
    }

    this->departments[dIdx].addMember(empId);
    this->staff[eIdx]->setDepartmentID(deptId);

    int deptMgrId = this->departments[dIdx].getManagerID();
    if (deptMgrId >= 0 && deptMgrId != empId) {
        assignEmployeeToManager(empId, deptMgrId);
    }
    return 1;
}

int Company::getDepartmentPayroll(int deptId) const {
    int dIdx = findDepartmentIndexByID(deptId);
    if (dIdx == -1) return 0;

    int total = 0;
    const Department& dept = this->departments[dIdx];
    int mCount = dept.getMemberCount();
    for (int i = 0; i < mCount; ++i) {
        int eIdx = findIndexByID(dept.getMemberID(i));
        if (eIdx != -1) {
            total += this->staff[eIdx]->calculateCompensation();
        }
    }

    int mgrId = dept.getManagerID();
    if (mgrId >= 0 && dept.hasMember(mgrId) == 0) {
        int mIdx = findIndexByID(mgrId);
        if (mIdx != -1) {
            total += this->staff[mIdx]->calculateCompensation();
        }
    }
    return total;
}

// --- Company-Controlled Project Catalog & Mandatory PM ---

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
        return 0;
    }
    if (this->projectCount >= this->projectCapacity) {
        resizeProjects(this->projectCapacity * 2);
    }
    this->projects[this->projectCount] = proj;
    ++this->projectCount;
    return 1;
}

int Company::createProjectWithPM(int id, const char* name, const char* location,
                                 const char* category, int budget, int pmId) {
    if (findProjectIndexByID(id) != -1) return 0;
    if (getProjectManagerByID(pmId) == nullptr) return 0; // Must have a valid ProjectManager

    Project proj(id, name, location, budget, category, "Planned");
    if (addProject(proj) == 0) return 0;
    return assignProjectPM(id, pmId);
}

int Company::updateProject(int projId, const char* name, const char* location, int budget) {
    int pIdx = findProjectIndexByID(projId);
    if (pIdx == -1) return 0;

    this->projects[pIdx].set(projId, name, location, budget);
    for (int i = 0; i < this->count; ++i) {
        this->staff[i]->update_project_by_id(projId, name, location, budget);
    }
    return 1;
}

int Company::updateProjectFull(int projId, const char* name, const char* location,
                               const char* category, const char* status, int budget) {
    int pIdx = findProjectIndexByID(projId);
    if (pIdx == -1) return 0;

    this->projects[pIdx].set(projId, name, location, budget, category, status);
    for (int i = 0; i < this->count; ++i) {
        this->staff[i]->update_project_by_id(projId, name, location, budget);
        if (this->staff[i]->has_project(projId) != 0) {
            // Sync category/status on employee copy if present
            for (int j = 0; j < this->staff[i]->get_num_of_projects(); ++j) {
                if (this->staff[i]->get_project_id(j) == projId) {
                    this->staff[i]->set_project(j, projId, name, location, budget);
                }
            }
        }
    }
    return 1;
}

int Company::setProjectStatus(int projId, const char* status) {
    int pIdx = findProjectIndexByID(projId);
    if (pIdx == -1 || status == nullptr || status[0] == '\0') return 0;
    this->projects[pIdx].setStatus(status);
    return 1;
}

int Company::removeProjectByID(int projId) {
    int pIdx = findProjectIndexByID(projId);
    if (pIdx == -1) return 0;

    int mgrId = this->projects[pIdx].getManagerID();
    if (mgrId >= 0) {
        Manager* mgr = getManagerByID(mgrId);
        if (mgr != nullptr) {
            mgr->removeManagedProject(projId);
        }
    }

    for (int i = 0; i < this->count; ++i) {
        this->staff[i]->remove_project_by_id(projId);
    }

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

int Company::assignProjectPM(int projId, int pmId) {
    int pIdx = findProjectIndexByID(projId);
    ProjectManager* pm = getProjectManagerByID(pmId);
    if (pIdx == -1 || pm == nullptr) return 0; // Strictly requires a ProjectManager

    return assignProjectManager(projId, pmId);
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

// --- Distribution & Payroll Analytics ---

int Company::getProjectCountByLocation(const char* location) const {
    if (location == nullptr) return 0;
    int total = 0;
    for (int i = 0; i < this->projectCount; ++i) {
        if (equals_case_insensitive(this->projects[i].getLocation(), location) != 0) {
            ++total;
        }
    }
    return total;
}

int Company::getProjectCountByCategory(const char* category) const {
    if (category == nullptr) return 0;
    int total = 0;
    for (int i = 0; i < this->projectCount; ++i) {
        if (equals_case_insensitive(this->projects[i].getCategory(), category) != 0) {
            ++total;
        }
    }
    return total;
}

int Company::getBudgetByLocation(const char* location) const {
    if (location == nullptr) return 0;
    int total = 0;
    for (int i = 0; i < this->projectCount; ++i) {
        if (equals_case_insensitive(this->projects[i].getLocation(), location) != 0) {
            total += this->projects[i].getBudget();
        }
    }
    return total;
}

int Company::getBudgetByCategory(const char* category) const {
    if (category == nullptr) return 0;
    int total = 0;
    for (int i = 0; i < this->projectCount; ++i) {
        if (equals_case_insensitive(this->projects[i].getCategory(), category) != 0) {
            total += this->projects[i].getBudget();
        }
    }
    return total;
}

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

int Company::getTotalCompensationPayroll() const {
    int total = 0;
    for (int i = 0; i < this->count; ++i) {
        total += this->staff[i]->calculateCompensation();
    }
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
    // 1. Department Partitions (one per role type)
    addDepartment(Department(1, "Engineering", "Engineer"));
    addDepartment(Department(2, "Sales", "Salesperson"));
    addDepartment(Department(3, "Human Resources", "HRSpecialist"));
    addDepartment(Department(4, "Project Management Office", "ProjectManager"));

    // 2. Department Managers & Project Managers
    addManager(Manager(101, "Mohamed Yasser", 22000, "Engineering", 3000));
    addManager(Manager(102, "Hany Adel", 20000, "Sales", 2500));
    addManager(Manager(103, "Mona Tarek", 19000, "Human Resources", 2000));
    addManager(ProjectManager(104, "Laila Mansour", 26000, "Project Management Office", 3500, "Agile", 1));
    addManager(ProjectManager(105, "Khaled Nabil", 23000, "Project Management Office", 2000, "Scrum", 1));

    assignDepartmentManager(1, 101);
    assignDepartmentManager(2, 102);
    assignDepartmentManager(3, 103);
    assignDepartmentManager(4, 104);

    // 3. Specialized Employees (auto-partitioned by role into Departments & Managers)
    addStaffToPartition(Engineer(201, "Sara Ahmed", 15000, "Backend", 10, 150));
    addStaffToPartition(Engineer(202, "Omar Hassan", 16000, "Data & AI", 8, 200));
    addStaffToPartition(Salesperson(203, "Youssef Samir", 11000, 120000, 5));
    addStaffToPartition(Salesperson(204, "Salma Fathy", 12000, 95000, 4));
    addStaffToPartition(HRSpecialist(205, "Nadia Adel", 13000, "Recruiting", 6, 400));
    assignEmployeeToDepartment(105, 4);

    // 4. Company Projects (every Project requires a ProjectManager)
    createProjectWithPM(1, "Payroll Engine", "Cairo", "Software", 50000, 104);
    setProjectStatus(1, "Active");

    createProjectWithPM(2, "Cloud AI Analytics", "Giza", "Data & AI", 90000, 105);
    setProjectStatus(2, "Active");

    createProjectWithPM(3, "Enterprise CRM Rollout", "Cairo", "Sales & Marketing", 45000, 105);
    setProjectStatus(3, "Planned");

    createProjectWithPM(4, "Alexandria Data Center", "Alexandria", "Infrastructure", 120000, 104);
    setProjectStatus(4, "Completed");

    // 5. Assign Cross-Functional Teams to Projects
    assignProjectToEmployee(1, 201);
    assignProjectToEmployee(1, 205);
    assignProjectToEmployee(2, 202);
    assignProjectToEmployee(2, 201);
    assignProjectToEmployee(3, 203);
    assignProjectToEmployee(3, 204);
    assignProjectToEmployee(4, 202);
    assignProjectToEmployee(4, 203);
}
