#include <iostream>
#include <cstring>
#include "Employee.h"

using namespace std;

// --- Internal helpers ---

// Allocates a new null-terminated copy of `src` (returns empty C-string if `src` is nullptr).
static char* copy_cstr(const char* src) {
    if (src == nullptr) {
        char* empty = new char[1];
        empty[0] = '\0';
        return empty;
    }
    char* dst = new char[strlen(src) + 1];
    strcpy(dst, src);
    return dst;
}

// Concatenates `left` and `right` into a newly allocated C-string.
static char* concat_cstr(const char* left, const char* right) {
    const char* l = (left != nullptr) ? left : "";
    const char* r = (right != nullptr) ? right : "";
    char* dst = new char[strlen(l) + strlen(r) + 1];
    strcpy(dst, l);
    strcat(dst, r);
    return dst;
}

// --- Constructors & Virtual Destructor (Rule of Three) ---

Employee::Employee() {
    this->ID = 0;
    this->name = copy_cstr("");
    this->salary = 0;
    this->managerID = -1;
    this->departmentID = -1;
    this->proj = nullptr;
    this->num_of_projects = 0;
}

Employee::Employee(int ID, const char name[], int salary) {
    this->ID = ID;
    this->name = copy_cstr(name);
    this->salary = salary;
    this->managerID = -1;
    this->departmentID = -1;
    this->proj = nullptr;
    this->num_of_projects = 0;
}

Employee::Employee(const Employee& employee) {
    this->ID = employee.ID;
    this->name = copy_cstr(employee.name);
    this->salary = employee.salary;
    this->managerID = employee.managerID;
    this->departmentID = employee.departmentID;
    this->num_of_projects = employee.num_of_projects;

    if (employee.num_of_projects > 0 && employee.proj != nullptr) {
        this->proj = new Project[employee.num_of_projects];
        for (int i = 0; i < employee.num_of_projects; ++i) {
            this->proj[i] = employee.proj[i]; // Deep copy via Project::operator=
        }
    } else {
        this->proj = nullptr;
    }
}

Employee::~Employee() {
    delete[] this->name;
    this->name = nullptr;
    delete[] this->proj; // Automatically invokes ~Project() for every element
    this->proj = nullptr;
    this->num_of_projects = 0;
}

// --- Polymorphic Interface ---

Employee* Employee::clone() const {
    return new Employee(*this);
}

const char* Employee::getRole() const {
    return "Employee";
}

int Employee::isManager() const {
    return 0;
}

int Employee::isProjectManager() const {
    return 0;
}

int Employee::calculateCompensation() const {
    return this->salary;
}

void Employee::printDetails() const {
    int totalComp = calculateCompensation();
    cout << "[" << getRole() << "] ID : " << this->ID
         << " | Name : " << this->name
         << " | Salary : " << this->salary;
    if (totalComp != this->salary) {
        cout << " | Total Comp : " << totalComp;
    }
    if (this->departmentID >= 0) {
        cout << " | Dept ID : " << this->departmentID;
    }
    if (this->managerID >= 0) {
        cout << " | Manager ID : " << this->managerID;
    }
    cout << " | Projects : " << this->num_of_projects << endl;
    print_projects();
}

// --- Employee Getters ---

int Employee::getID() const {
    return this->ID;
}

const char* Employee::getName() const {
    return this->name;
}

int Employee::getSalary() const {
    return this->salary;
}

int Employee::getManagerID() const {
    return this->managerID;
}

int Employee::getDepartmentID() const {
    return this->departmentID;
}

int Employee::get_num_of_projects() const {
    return this->num_of_projects;
}

// --- Safe Project Accessors ---

int Employee::get_project_id(int index) const {
    if (this->proj == nullptr || index < 0 || index >= this->num_of_projects) return -1;
    return this->proj[index].getID();
}

const char* Employee::get_project_name(int index) const {
    if (this->proj == nullptr || index < 0 || index >= this->num_of_projects) return "";
    return this->proj[index].getName();
}

const char* Employee::get_project_location(int index) const {
    if (this->proj == nullptr || index < 0 || index >= this->num_of_projects) return "";
    return this->proj[index].getLocation();
}

int Employee::get_project_budget(int index) const {
    if (this->proj == nullptr || index < 0 || index >= this->num_of_projects) return 0;
    return this->proj[index].getBudget();
}

// --- Employee & Project Setters ---

void Employee::setID(int id) {
    this->ID = id;
}

void Employee::setName(const char name[]) {
    char* new_name = copy_cstr(name);
    delete[] this->name;
    this->name = new_name;
}

void Employee::setSalary(int salary) {
    this->salary = salary;
}

void Employee::setManagerID(int mgrId) {
    this->managerID = mgrId;
}

void Employee::setDepartmentID(int deptId) {
    this->departmentID = deptId;
}

void Employee::set_num_of_projects(int num_of_projects) {
    if (num_of_projects <= 0) {
        delete[] this->proj;
        this->proj = nullptr;
        this->num_of_projects = 0;
        return;
    }
    if (num_of_projects == this->num_of_projects) return;

    // Preserve existing projects up to the new size
    Project* new_proj = new Project[num_of_projects];
    int keep = (this->num_of_projects < num_of_projects) ? this->num_of_projects : num_of_projects;
    for (int i = 0; i < keep; ++i) {
        new_proj[i] = this->proj[i];
    }

    delete[] this->proj;
    this->proj = new_proj;
    this->num_of_projects = num_of_projects;
}

void Employee::set_project(int index, int id, const char* name, const char* location, int budget) {
    if (this->proj == nullptr || index < 0 || index >= this->num_of_projects) return;
    this->proj[index].set(id, name, location, budget);
}

void Employee::add_project(int id, const char* name, const char* location, int budget) {
    int new_index = this->num_of_projects;
    set_num_of_projects(new_index + 1);
    set_project(new_index, id, name, location, budget);
}

// --- Project Sync Helpers ---

int Employee::has_project(int projId) const {
    for (int i = 0; i < this->num_of_projects; ++i) {
        if (this->proj[i].getID() == projId) return 1;
    }
    return 0;
}

int Employee::remove_project_by_id(int projId) {
    for (int i = 0; i < this->num_of_projects; ++i) {
        if (this->proj[i].getID() == projId) {
            int newCount = this->num_of_projects - 1;
            if (newCount <= 0) {
                delete[] this->proj;
                this->proj = nullptr;
                this->num_of_projects = 0;
            } else {
                Project* next = new Project[newCount];
                int dst = 0;
                for (int j = 0; j < this->num_of_projects; ++j) {
                    if (j != i) {
                        next[dst] = this->proj[j];
                        ++dst;
                    }
                }
                delete[] this->proj;
                this->proj = next;
                this->num_of_projects = newCount;
            }
            return 1;
        }
    }
    return 0;
}

int Employee::update_project_by_id(int projId, const char* name, const char* location, int budget) {
    for (int i = 0; i < this->num_of_projects; ++i) {
        if (this->proj[i].getID() == projId) {
            this->proj[i].set(projId, name, location, budget);
            return 1;
        }
    }
    return 0;
}

void Employee::print_projects() const {
    for (int i = 0; i < this->num_of_projects; ++i) {
        cout << "   - Project #" << (i + 1) << " ";
        this->proj[i].print();
        cout << endl;
    }
}

// --- Member Operators ---

Employee& Employee::operator=(const Employee& other) {
    if (this == &other) return *this;

    char* new_name = copy_cstr(other.name);
    Project* new_proj = nullptr;
    if (other.num_of_projects > 0 && other.proj != nullptr) {
        new_proj = new Project[other.num_of_projects];
        for (int i = 0; i < other.num_of_projects; ++i) {
            new_proj[i] = other.proj[i];
        }
    }

    delete[] this->name;
    delete[] this->proj;

    this->ID = other.ID;
    this->name = new_name;
    this->salary = other.salary;
    this->managerID = other.managerID;
    this->departmentID = other.departmentID;
    this->proj = new_proj;
    this->num_of_projects = other.num_of_projects;
    return *this;
}

int Employee::operator==(const Employee& other) const {
    if (this->ID != other.ID ||
        this->salary != other.salary ||
        this->num_of_projects != other.num_of_projects ||
        strcmp(this->name, other.name) != 0) {
        return 0;
    }
    for (int i = 0; i < this->num_of_projects; ++i) {
        if (!(this->proj[i] == other.proj[i])) {
            return 0;
        }
    }
    return 1;
}

int Employee::operator!=(const Employee& other) const {
    return (*this == other) ? 0 : 1;
}

// Compares by salary first; if salaries are equal, compares by number of projects.
int Employee::operator>(const Employee& other) const {
    if (this->salary != other.salary) {
        return (this->salary > other.salary) ? 1 : 0;
    }
    return (this->num_of_projects > other.num_of_projects) ? 1 : 0;
}

int Employee::operator<(const Employee& other) const {
    return (other > *this) ? 1 : 0;
}

int Employee::operator>=(const Employee& other) const {
    return (*this < other) ? 0 : 1;
}

int Employee::operator<=(const Employee& other) const {
    return (*this > other) ? 0 : 1;
}

Employee::operator const char*() const {
    return this->name;
}

Employee::operator int() const {
    return this->salary;
}

char* Employee::operator+(const Employee& other) const {
    char* left_with_space = concat_cstr(this->name, " ");
    char* combined = concat_cstr(left_with_space, other.name);
    delete[] left_with_space;
    return combined;
}

Employee Employee::operator+(const char* suffix) const {
    Employee result(*this);
    char* new_name = concat_cstr(this->name, suffix);
    delete[] result.name;
    result.name = new_name;
    return result;
}

Employee Employee::operator+(int bonus) const {
    Employee result(*this);
    result.salary += bonus;
    return result;
}

Employee& Employee::operator++() {
    ++this->salary;
    return *this;
}

Employee Employee::operator++(int) {
    Employee temp(*this);
    ++(*this);
    return temp;
}

// --- Friend Operators ---

Employee operator+(const char* prefix, const Employee& e) {
    Employee result(e);
    char* new_name = concat_cstr(prefix, e.name);
    delete[] result.name;
    result.name = new_name;
    return result;
}

Employee operator+(int bonus, const Employee& e) {
    Employee result(e);
    result.salary += bonus;
    return result;
}

// --- Non-member Helper Functions ---

Employee fill_employee(Employee emp) {
    int id = 0;
    int salary = 0;
    int count = 0;
    char buffer[256];
    char loc_buf[256];

    cout << "Enter Employee ID: ";
    cin >> id;
    emp.setID(id);

    cout << "Enter Employee Name: ";
    cin.ignore(1000, '\n');
    cin.getline(buffer, sizeof(buffer));
    emp.setName(buffer);

    cout << "Enter Employee Salary: ";
    cin >> salary;
    emp.setSalary(salary);

    cout << "Enter Number of Projects: ";
    cin >> count;
    emp.set_num_of_projects(count);

    for (int i = 0; i < count; ++i) {
        int proj_id = 0;
        cout << "  Project " << (i + 1) << " ID: ";
        cin >> proj_id;
        cin.ignore(1000, '\n');

        cout << "  Project " << (i + 1) << " Name: ";
        cin.getline(buffer, sizeof(buffer));

        cout << "  Project " << (i + 1) << " Location: ";
        cin.getline(loc_buf, sizeof(loc_buf));

        emp.set_project(i, proj_id, buffer, loc_buf);
    }

    return emp;
}

int total_salaries(const int* salaries, int size) {
    if (salaries == nullptr || size <= 0) return 0;
    int total = 0;
    for (int i = 0; i < size; ++i) {
        total += salaries[i];
    }
    return total;
}

void print_employee(const Employee& emp) {
    emp.printDetails();
}
