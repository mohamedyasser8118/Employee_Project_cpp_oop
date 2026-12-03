#ifndef PROJECT_H
#define PROJECT_H

/**
 * @brief First-class Project entity managed by Company and led by a ProjectManager.
 *
 * Tracks project metadata (`ID`, `name`, `location`, `budget`, `category`, `status`),
 * its responsible Project Manager (`managerID`), and assigned team members (`memberIDs`).
 * Uses only C-strings and `int` flags (`1`/`0`) — no `std::string` or `bool`.
 */
class Project {
private:
    int ID;
    char* name;
    char* location;
    char* category;      // Project kind (e.g., "Software", "Data & AI", "Sales & Marketing", "Infrastructure")
    char* status;        // Lifecycle status: "Planned", "Active", "Completed"
    int budget;
    int managerID;       // Responsible Project Manager's ID (-1 if unassigned)
    int* memberIDs;      // Dynamic array of assigned staff IDs
    int memberCount;
    int memberCapacity;

    void resizeMembers(int newCap);

public:
    // --- Constructors & Destructor (Rule of Three) ---
    Project();
    Project(int id, const char* name, const char* location, int budget = 0,
            const char* category = "General", const char* status = "Planned");
    Project(const Project& other);
    Project& operator=(const Project& other);
    ~Project();

    // --- Getters ---
    int getID() const;
    const char* getName() const;
    const char* getLocation() const;
    const char* getCategory() const;
    const char* getStatus() const;
    int getBudget() const;
    int getManagerID() const;
    int getPMID() const;
    int getMemberCount() const;
    int getMemberID(int index) const;

    // --- Setters ---
    void setID(int id);
    void setName(const char* name);
    void setLocation(const char* location);
    void setCategory(const char* category);
    void setStatus(const char* status);
    void setBudget(int budget);
    void setManagerID(int mgrId);
    void clearManager();
    void setPMID(int pmId);
    void clearPM();
    void set(int id, const char* name, const char* location, int budget = 0,
             const char* category = nullptr, const char* status = nullptr);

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
