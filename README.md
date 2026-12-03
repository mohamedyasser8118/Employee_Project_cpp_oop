# Employee Project — C++ OOP

A progressive **C++ Object-Oriented Programming (OOP)** learning project modeling a full company organization with `Project`, `Department`, `Employee`, `Manager`, specialized staff roles (`Engineer`, `Salesperson`, `HRSpecialist`, `ProjectManager`), `Company`, and an interactive Windows `ConsoleUI` dashboard.  
The repository is structured in **stages** (tracked with Git tags) to demonstrate and practice core OOP principles step by step—strictly using C-strings (`char*` / `const char*`) and `int` (`1` / `0`) with **no `std::string` and no `bool`**.

---

## Project Structure

- `Project.h` / `Project.cpp` — First-class `Project` entity (`ID`, `name`, `location`, `category`/kind, `status`, `budget`, responsible `managerID`, and assigned `memberIDs`)
- `Department.h` / `Department.cpp` — `Department` partition class per staff role type (`Engineer`, `Salesperson`, `HRSpecialist`, `ProjectManager`), led by a Manager
- `Employee.h` / `Employee.cpp` — Base `Employee` class (virtual destructor & polymorphic `clone`, `getRole`, `isManager`, `isProjectManager`, `calculateCompensation`, `printDetails`, Rule of Three, overloaded operators)
- `Manager.h` / `Manager.cpp` — Derived `Manager` class (`class Manager : public Employee`) with `department`, `managementAllowance`, `teamIDs`, and `managedProjectIDs`
- `StaffRoles.h` / `StaffRoles.cpp` — Derived roles (`Engineer`, `Salesperson`, `HRSpecialist`) and multi-level `ProjectManager` (`Employee -> Manager -> ProjectManager`)
- `Company.h` / `Company.cpp` — `Company` orchestrator owning polymorphic staff (`Employee**`), `Department*` partitions, and `Project*` catalog with mandatory PM enforcement and referential integrity
- `ConsoleUI.h` / `ConsoleUI.cpp` — Reusable Windows console UI class (arrow-key menus, colored banners, and multi-field dynamic line editor)
- `main.cpp` — Interactive Company HR Management dashboard + 13-section `<cassert>` unit test suite (`--test`)
- `.gitignore` — Excludes compiled binaries (`*.exe`, `*.o`, `*.out`)

---

## Progress & Stages

| Stage | GitHub Snapshot | Focus |
|---|---|---|
| **Stage 1** | [View `stage-1`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-1) | Classes, Encapsulation, Constructors, Getters & Setters |
| **Stage 2** | [View `stage-2`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-2) | Dynamic Memory, Private Nested `projects`, Rule of Three, Operator Overloading |
| **Stage 3** | [View `stage-3`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-3) | Interactive Company HR Dashboard (`ConsoleUI` + `Company`) |
| **Stage 4** | [View `stage-4`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-4) | First-Class `Project`, `Manager` Inheritance, Polymorphism & Team Hierarchy |
| **Stage 5** | [View `stage-5`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-5) | Specialized Staff Roles, Department Partitions, Mandatory PMs & Categorized Projects |

### Stage 1 ([`stage-1`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-1)) — Classes, Encapsulation, Constructors, Getters & Setters
- Split `Employee.h` / `Employee.cpp`, encapsulated private fields, constructors, getters/setters, and initial `<cassert>` tests.

### Stage 2 ([`stage-2`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-2)) — Dynamic Memory, Composition, Rule of Three & Operator Overloading
- Dynamic `char*` & `projects*`, private nested `struct projects`, Rule of Three, and overloaded operators (`==`, `!=`, `>`, `<`, `>=`, `<=`, `const char*`, `explicit int`, `+`, `++`).

### Stage 3 ([`stage-3`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-3)) — Interactive Company HR Dashboard (`ConsoleUI` + `Company`)
- Refactored menu and dynamic line editor into `ConsoleUI`, added `Company` dynamic array manager, and unified everything in one interactive window.

### Stage 4 ([`stage-4`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-4)) — First-Class `Project`, `Manager` Inheritance, Polymorphism & Team Hierarchy
- Promoted `Project` out of `Employee`, added `Manager : public Employee`, upgraded `Company` to polymorphic `Employee**` storage, and enforced referential integrity.

### Stage 5 ([`stage-5`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-5)) — Specialized Staff Roles, Department Partitions, Mandatory PMs & Categorized Projects
- **Specialized Polymorphic Roles (`StaffRoles.h` / `StaffRoles.cpp`):**
  - `Engineer : public Employee` (specialization + overtime hours & rate)
  - `Salesperson : public Employee` (total sales + commission %)
  - `HRSpecialist : public Employee` (focus area + hires completed & bonus per hire)
  - `ProjectManager : public Manager` (multi-level inheritance adding methodology + PMP certification bonus)
  - Polymorphic `calculateCompensation()` computes role-specific total compensation across all staff.
- **Department Partitions (`Department.h` / `Department.cpp`):**
  - Divides the company into partitions per role type (`Engineering`, `Sales`, `Human Resources`, `Project Management Office`), each led by an assigned `Manager`.
  - `Company::addStaffToPartition` automatically routes new hires to their matching department and supervising manager, with per-department payroll calculation (`getDepartmentPayroll`).
- **Mandatory Project Manager & Project Categorization (`Project.h` / `Company.cpp`):**
  - `createProjectWithPM` and `assignProjectPM` strictly require a `ProjectManager` (`isProjectManager() == 1`), rejecting non-PM managers or regular employees.
  - Projects track **Location** (`Cairo`, `Giza`, `Alexandria`, ...), **Kind/Category** (`Software`, `Data & AI`, `Sales & Marketing`, `Infrastructure`), and **Status** (`Planned`, `Active`, `Completed`), with distribution & budget analytics by location and category.

---

## How to Build & Run

Compile all `.cpp` files together using `g++`:

```powershell
g++ -Wall -Wextra main.cpp Project.cpp Department.cpp Employee.cpp Manager.cpp StaffRoles.cpp Company.cpp ConsoleUI.cpp -o main.exe
.\main.exe
```

To run the automated unit tests directly without launching the interactive menu:

```powershell
.\main.exe --test
```
