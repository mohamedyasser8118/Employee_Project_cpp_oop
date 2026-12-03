#include <iostream>
#include <cstring>
#include "Project.h"

using namespace std;

// --- Internal helper ---

static char* dup_project_cstr(const char* src) {
    if (src == nullptr) {
        char* empty = new char[1];
        empty[0] = '\0';
        return empty;
    }
    char* dst = new char[strlen(src) + 1];
    strcpy(dst, src);
    return dst;
}

// --- Private resize helper ---

void Project::resizeMembers(int newCap) {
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

Project::Project() {
    this->ID = 0;
    this->name = dup_project_cstr("");
    this->location = dup_project_cstr("");
    this->category = dup_project_cstr("General");
    this->status = dup_project_cstr("Planned");
    this->budget = 0;
    this->managerID = -1;
    this->memberIDs = nullptr;
    this->memberCount = 0;
    this->memberCapacity = 0;
}

Project::Project(int id, const char* name, const char* location, int budget,
                 const char* category, const char* status) {
    this->ID = id;
    this->name = dup_project_cstr(name);
    this->location = dup_project_cstr(location);
    this->category = dup_project_cstr(category != nullptr ? category : "General");
    this->status = dup_project_cstr(status != nullptr ? status : "Planned");
    this->budget = budget;
    this->managerID = -1;
    this->memberIDs = nullptr;
    this->memberCount = 0;
    this->memberCapacity = 0;
}

Project::Project(const Project& other) {
    this->ID = other.ID;
    this->name = dup_project_cstr(other.name);
    this->location = dup_project_cstr(other.location);
    this->category = dup_project_cstr(other.category);
    this->status = dup_project_cstr(other.status);
    this->budget = other.budget;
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

Project& Project::operator=(const Project& other) {
    if (this == &other) return *this;

    char* newName = dup_project_cstr(other.name);
    char* newLoc = dup_project_cstr(other.location);
    char* newCat = dup_project_cstr(other.category);
    char* newStatus = dup_project_cstr(other.status);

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
    delete[] this->location;
    delete[] this->category;
    delete[] this->status;
    delete[] this->memberIDs;

    this->ID = other.ID;
    this->name = newName;
    this->location = newLoc;
    this->category = newCat;
    this->status = newStatus;
    this->budget = other.budget;
    this->managerID = other.managerID;
    this->memberIDs = newMembers;
    this->memberCount = newCount;
    this->memberCapacity = newCap;
    return *this;
}

Project::~Project() {
    delete[] this->name;
    delete[] this->location;
    delete[] this->category;
    delete[] this->status;
    delete[] this->memberIDs;
    this->name = nullptr;
    this->location = nullptr;
    this->category = nullptr;
    this->status = nullptr;
    this->memberIDs = nullptr;
    this->memberCount = 0;
    this->memberCapacity = 0;
}

// --- Getters ---

int Project::getID() const {
    return this->ID;
}

const char* Project::getName() const {
    return this->name;
}

const char* Project::getLocation() const {
    return this->location;
}

const char* Project::getCategory() const {
    return this->category;
}

const char* Project::getStatus() const {
    return this->status;
}

int Project::getBudget() const {
    return this->budget;
}

int Project::getManagerID() const {
    return this->managerID;
}

int Project::getPMID() const {
    return this->managerID;
}

int Project::getMemberCount() const {
    return this->memberCount;
}

int Project::getMemberID(int index) const {
    if (this->memberIDs == nullptr || index < 0 || index >= this->memberCount) return -1;
    return this->memberIDs[index];
}

// --- Setters ---

void Project::setID(int id) {
    this->ID = id;
}

void Project::setName(const char* name) {
    char* next = dup_project_cstr(name);
    delete[] this->name;
    this->name = next;
}

void Project::setLocation(const char* location) {
    char* next = dup_project_cstr(location);
    delete[] this->location;
    this->location = next;
}

void Project::setCategory(const char* category) {
    char* next = dup_project_cstr(category != nullptr ? category : "General");
    delete[] this->category;
    this->category = next;
}

void Project::setStatus(const char* status) {
    char* next = dup_project_cstr(status != nullptr ? status : "Planned");
    delete[] this->status;
    this->status = next;
}

void Project::setBudget(int budget) {
    this->budget = budget;
}

void Project::setManagerID(int mgrId) {
    this->managerID = mgrId;
}

void Project::clearManager() {
    this->managerID = -1;
}

void Project::setPMID(int pmId) {
    this->managerID = pmId;
}

void Project::clearPM() {
    this->managerID = -1;
}

void Project::set(int id, const char* name, const char* location, int budget,
                  const char* category, const char* status) {
    char* nextName = dup_project_cstr(name);
    char* nextLoc = dup_project_cstr(location);
    char* nextCat = (category != nullptr) ? dup_project_cstr(category) : nullptr;
    char* nextStatus = (status != nullptr) ? dup_project_cstr(status) : nullptr;

    delete[] this->name;
    delete[] this->location;
    this->ID = id;
    this->name = nextName;
    this->location = nextLoc;
    this->budget = budget;

    if (nextCat != nullptr) {
        delete[] this->category;
        this->category = nextCat;
    }
    if (nextStatus != nullptr) {
        delete[] this->status;
        this->status = nextStatus;
    }
}

// --- Team Member Management ---

int Project::hasMember(int empId) const {
    for (int i = 0; i < this->memberCount; ++i) {
        if (this->memberIDs[i] == empId) return 1;
    }
    return 0;
}

int Project::addMember(int empId) {
    if (hasMember(empId) != 0) return 0;

    if (this->memberCount >= this->memberCapacity) {
        int nextCap = (this->memberCapacity > 0) ? (this->memberCapacity * 2) : 4;
        resizeMembers(nextCap);
    }
    this->memberIDs[this->memberCount] = empId;
    ++this->memberCount;
    return 1;
}

int Project::removeMember(int empId) {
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

int Project::operator==(const Project& other) const {
    return (this->ID == other.ID &&
            this->budget == other.budget &&
            strcmp(this->name, other.name) == 0 &&
            strcmp(this->location, other.location) == 0 &&
            strcmp(this->category, other.category) == 0 &&
            strcmp(this->status, other.status) == 0) ? 1 : 0;
}

int Project::operator!=(const Project& other) const {
    return (*this == other) ? 0 : 1;
}

void Project::print() const {
    cout << "[ID: " << this->ID
         << ", Name: " << (this->name ? this->name : "")
         << ", Kind: " << (this->category ? this->category : "")
         << ", Location: " << (this->location ? this->location : "")
         << ", Budget: " << this->budget
         << ", Status: " << (this->status ? this->status : "") << "]";
}
