#ifndef PROJECT_H
#define PROJECT_H

/**
 * @brief First-class Project entity managed by Company and assigned to Managers and Employees.
 *
 * Manages its own dynamic C-strings (`name`, `location`) and dynamic `memberIDs` array
 * via the Rule of Three. Uses only C-strings and `int` flags (`1`/`0`) — no `std::string` or `bool`.
 */
class Project {
private:
    int ID;
    char* name;
    char* location;
    int budget;
    int managerID;       // Responsible Manager's ID (-1 if unassigned)
    int* memberIDs;      // Dynamic array of assigned Employee IDs
    int memberCount;
    int memberCapacity;

    void resizeMembers(int newCap);

public:
    // --- Constructors & Destructor (Rule of Three) ---
    Project();
    Project(int id, const char* name, const char* location, int budget = 0);
    Project(const Project& other);
    Project& operator=(const Project& other);
    ~Project();

    // --- Getters ---
    int getID() const;
    const char* getName() const;
    const char* getLocation() const;
    int getBudget() const;
    int getManagerID() const;
    int getMemberCount() const;
    int getMemberID(int index) const;

    // --- Setters ---
    void setID(int id);
    void setName(const char* name);
    void setLocation(const char* location);
    void setBudget(int budget);
    void setManagerID(int mgrId);
    void clearManager();
    void set(int id, const char* name, const char* location, int budget = 0);

    // --- Team Member Management (ID-based) ---
    int addMember(int empId);
    int removeMember(int empId);
    int hasMember(int empId) const;

    // --- Operators & Display ---
    int operator==(const Project& other) const;
    int operator!=(const Project& other) const;
    void print() const;
};

#endif
