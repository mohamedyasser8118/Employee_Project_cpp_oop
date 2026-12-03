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

// --- Nested Employee::projects methods (manages its own dynamic memory) ---

Employee::projects::projects() {
    this->ID = 0;
    this->name = copy_cstr("");
    this->location = copy_cstr("");
}

Employee::projects::projects(int id, const char* name, const char* location) {
    this->ID = id;
    this->name = copy_cstr(name);
    this->location = copy_cstr(location);
}

Employee::projects::projects(const projects& other) {
    this->ID = other.ID;
    this->name = copy_cstr(other.name);
    this->location = copy_cstr(other.location);
}

Employee::projects& Employee::projects::operator=(const projects& other) {
    if (this == &other) return *this;

    // Allocate new buffers before releasing old ones (exception-safe)
    char* new_name = copy_cstr(other.name);
    char* new_loc = copy_cstr(other.location);
    delete[] this->name;
    delete[] this->location;

    this->ID = other.ID;
    this->name = new_name;
    this->location = new_loc;
    return *this;
}

Employee::projects::~projects() {
    delete[] this->name;
    delete[] this->location;
    this->name = nullptr;
    this->location = nullptr;
}

int Employee::projects::operator==(const projects& other) const {
    return (this->ID == other.ID &&
            strcmp(this->name, other.name) == 0 &&
            strcmp(this->location, other.location) == 0) ? 1 : 0;
}

void Employee::projects::set(int id, const char* name, const char* location) {
    char* new_name = copy_cstr(name);
    char* new_loc = copy_cstr(location);
    delete[] this->name;
    delete[] this->location;

    this->ID = id;
    this->name = new_name;
    this->location = new_loc;
}

void Employee::projects::print() const {
    cout << "[ID: " << this->ID
         << ", Name: " << (this->name ? this->name : "")
         << ", Location: " << (this->location ? this->location : "")
         << "]";
}

// --- Constructors & Destructor (Rule of Three) ---

Employee::Employee() {
    this->ID = 0;
    this->name = copy_cstr("");
    this->salary = 0;
    this->proj = nullptr;
    this->num_of_projects = 0;
}

Employee::Employee(int ID, const char name[], int salary) {
    this->ID = ID;
    this->name = copy_cstr(name);
    this->salary = salary;
    this->proj = nullptr;
    this->num_of_projects = 0;
}

Employee::Employee(const Employee& employee) {
    this->ID = employee.ID;
    this->name = copy_cstr(employee.name);
    this->salary = employee.salary;
    this->num_of_projects = employee.num_of_projects;

    if (employee.num_of_projects > 0 && employee.proj != nullptr) {
        this->proj = new projects[employee.num_of_projects];
        for (int i = 0; i < employee.num_of_projects; ++i) {
            this->proj[i] = employee.proj[i]; // Deep copy via projects::operator=
        }
    } else {
        this->proj = nullptr;
    }
}

Employee::~Employee() {
    delete[] this->name;
    this->name = nullptr;
    delete[] this->proj; // Automatically invokes ~projects() for every element
    this->proj = nullptr;
    this->num_of_projects = 0;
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

int Employee::get_num_of_projects() const {
    return this->num_of_projects;
}

// --- Safe Project Accessors ---

int Employee::get_project_id(int index) const {
    if (this->proj == nullptr || index < 0 || index >= this->num_of_projects) return -1;
    return this->proj[index].ID;
}

const char* Employee::get_project_name(int index) const {
    if (this->proj == nullptr || index < 0 || index >= this->num_of_projects) return "";
    return this->proj[index].name;
}

const char* Employee::get_project_location(int index) const {
    if (this->proj == nullptr || index < 0 || index >= this->num_of_projects) return "";
    return this->proj[index].location;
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

void Employee::set_num_of_projects(int num_of_projects) {
    if (num_of_projects <= 0) {
        delete[] this->proj;
        this->proj = nullptr;
        this->num_of_projects = 0;
        return;
    }
    if (num_of_projects == this->num_of_projects) return;

    // Preserve existing projects up to the new size
    projects* new_proj = new projects[num_of_projects];
    int keep = (this->num_of_projects < num_of_projects) ? this->num_of_projects : num_of_projects;
    for (int i = 0; i < keep; ++i) {
        new_proj[i] = this->proj[i];
    }

    delete[] this->proj;
    this->proj = new_proj;
    this->num_of_projects = num_of_projects;
}

void Employee::set_project(int index, int id, const char* name, const char* location) {
    if (this->proj == nullptr || index < 0 || index >= this->num_of_projects) return;
    this->proj[index].set(id, name, location);
}

void Employee::add_project(int id, const char* name, const char* location) {
    int new_index = this->num_of_projects;
    set_num_of_projects(new_index + 1);
    set_project(new_index, id, name, location);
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
    projects* new_proj = nullptr;
    if (other.num_of_projects > 0 && other.proj != nullptr) {
        new_proj = new projects[other.num_of_projects];
        for (int i = 0; i < other.num_of_projects; ++i) {
            new_proj[i] = other.proj[i];
        }
    }

    delete[] this->name;
    delete[] this->proj;

    this->ID = other.ID;
    this->name = new_name;
    this->salary = other.salary;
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
    cin.ignore(1000, '\n'); // Clear remaining newline/spaces before getline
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
    cout << "ID : " << emp.getID()
         << " | Name : " << emp.getName()
         << " | Salary : " << emp.getSalary()
         << " | Projects : " << emp.get_num_of_projects() << endl;
    emp.print_projects();
}
