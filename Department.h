#ifndef DEPARTMENT_H
#define DEPARTMENT_H

/**
 * @brief Represents a Company department partition dedicated to an employee role type.
 *
 * Each Department has an ID, name, target `roleType` (e.g., "Engineer", "Salesperson",
 * "HRSpecialist", "ProjectManager"), an assigned department Manager (`managerID`),
 * and a dynamic array of member IDs (`memberIDs`).
 * Uses only C-strings and `int` flags (`1`/`0`) — no `std::string` or `bool`.
 */
class Department {
private:
    int ID;
    char* name;
    char* roleType;
    int managerID;       // ID of Department Manager (-1 if vacant)
    int* memberIDs;
    int memberCount;
    int memberCapacity;

    void resizeMembers(int newCap);

public:
    // --- Constructors & Destructor (Rule of Three) ---
    Department();
    Department(int id, const char* name, const char* roleType);
    Department(const Department& other);
    Department& operator=(const Department& other);
    ~Department();

    // --- Getters ---
    int getID() const;
    const char* getName() const;
    const char* getRoleType() const;
    int getManagerID() const;
    int getMemberCount() const;
    int getMemberID(int index) const;

    // --- Setters ---
    void setID(int id);
    void setName(const char* name);
    void setRoleType(const char* roleType);
    void setManagerID(int mgrId);
    void clearManager();

    // --- Member Management (ID-based) ---
    int addMember(int empId);
    int removeMember(int empId);
    int hasMember(int empId) const;

    // --- Operators & Display ---
    int operator==(const Department& other) const;
    int operator!=(const Department& other) const;
    void print() const;
};

#endif
