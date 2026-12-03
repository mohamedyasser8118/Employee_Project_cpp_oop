# Employee Project — C++ OOP

A progressive **C++ Object-Oriented Programming (OOP)** learning project modeling a company with `Project`, `Employee`, `Manager` (inheritance & polymorphism), `Company`, and an interactive Windows `ConsoleUI` dashboard.  
The repository is structured in **stages** (tracked with Git tags) to demonstrate and practice core OOP principles step by step—strictly using C-strings (`char*` / `const char*`) and `int` (`1` / `0`) with **no `std::string` and no `bool`**.

---

## Project Structure

- `Project.h` / `Project.cpp` — First-class `Project` entity (ID, name, location, budget, responsible manager ID, and assigned employee IDs)
- `Employee.h` / `Employee.cpp` — Base `Employee` class (virtual destructor & polymorphic methods, Rule of Three, overloaded operators, and `Project` tracking)
- `Manager.h` / `Manager.cpp` — Derived `Manager` class (`class Manager : public Employee`) owning a department, managed projects, and direct-report team IDs
- `Company.h` / `Company.cpp` — `Company` manager class owning polymorphic staff (`Employee**`) and the master `Project*` catalog with full referential integrity
- `ConsoleUI.h` / `ConsoleUI.cpp` — Reusable Windows console UI class (arrow-key menus, colored banners, and multi-field dynamic line editor)
- `main.cpp` — Interactive Company HR Management dashboard + `<cassert>` unit test suite (`--test`)
- `.gitignore` — Excludes compiled binaries (`*.exe`, `*.o`, `*.out`)

---

## Progress & Stages

| Stage | GitHub Snapshot | Focus |
|---|---|---|
| **Stage 1** | [View `stage-1`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-1) | Classes, Encapsulation, Constructors, Getters & Setters |
| **Stage 2** | [View `stage-2`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-2) | Dynamic Memory, Private Nested `projects`, Rule of Three, Operator Overloading |
| **Stage 3** | [View `stage-3`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-3) | Interactive Company HR Dashboard (`ConsoleUI` + `Company`) |
| **Stage 4** | [View `stage-4`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-4) | First-Class `Project`, `Manager` Inheritance, Polymorphism & Team Hierarchy |

### Stage 1 ([`stage-1`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-1)) — Classes, Encapsulation, Constructors, Getters & Setters
- **Header / Implementation Separation:** Split class declaration (`Employee.h`) from implementation (`Employee.cpp`).
- **Encapsulation:** Private data members (`ID`, `name`, `salary`) accessed through public getters/setters.
- **Constructors:** Default `Employee()` and parameterized `Employee(int ID, const char name[], int salary)`.
- **Testing:** Initial `<cassert>` checks in `main.cpp`.

---

### Stage 2 ([`stage-2`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-2)) — Dynamic Memory, Composition, Rule of Three & Operator Overloading
- **Dynamic C-Strings & Rule of Three:** Replaced fixed buffers with dynamic `char* name` and `projects* proj` plus custom copy constructor, `operator=`, and destructor.
- **Private Nested `struct projects`:** Encapsulated `projects` inside `Employee` with its own Rule of Three and bounds-checked accessors.
- **Operator Overloading:** `==`, `!=`, `>`, `<`, `>=`, `<=` (salary first, project count tie-breaker), `operator const char*()`, `explicit operator int()`, `+` (member & friend), and prefix/postfix `++`.
- **Non-Member Helpers:** `print_employee`, `fill_employee`, and `total_salaries`.

---

### Stage 3 ([`stage-3`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-3)) — Interactive Company HR Dashboard (`ConsoleUI` + `Company`)
- **`ConsoleUI`:** Arrow-key `showMenu(...)` and coordinate-based `readLine(...)` / `readInt(...)` with Insert/Overwrite toggle, Backspace, Delete, and ESC cancel.
- **`Company`:** Resizable dynamic array manager for CRUD, case-insensitive search, operator-based updates, payroll calculation, and Top Performer lookup.
- **Dashboard & Tests:** Single-window terminal UI plus automated `<cassert>` test suite (`--test`).

---

### Stage 4 ([`stage-4`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-4)) — First-Class `Project`, `Manager` Inheritance, Polymorphism & Team Hierarchy
- **Why:** In earlier stages `projects` was hidden inside `Employee`, so `Company` couldn't centrally own projects, assign managers responsible for them, or model employees working under managers.
- **How:**
  - **First-Class `Project` (`Project.h` / `Project.cpp`):** Promoted `projects` into a full `Project` class with `budget`, `managerID`, dynamic `memberIDs`, and Rule of Three.
  - **`Manager` Inheritance & Polymorphism (`Manager.h` / `Manager.cpp`):** Created `class Manager : public Employee` adding `department`, `teamIDs` (subordinates), and `managedProjectIDs` (project responsibility). `Employee` now uses `protected` members, a `virtual ~Employee()`, and virtual `clone()`, `getRole()`, `isManager()`, and `printDetails()`.
  - **Polymorphic `Company` & Referential Integrity (`Company.h` / `Company.cpp`):** Upgraded `Company` to store `Employee** staff` via `clone()` (preventing object slicing) and a master `Project* projects` catalog. Removing a manager or project automatically cleans up subordinate `managerID` links, team lists, and project assignments.
  - **Interactive Hierarchy Management (`main.cpp`):** Added dedicated screens for creating/assigning projects, managing Manager -> Employee teams, viewing full manager/subordinate hierarchies, and 12 automated `<cassert>` test sections.

---

## How to Build & Run

Compile all `.cpp` files together using `g++`:

```powershell
g++ -Wall -Wextra main.cpp Project.cpp Employee.cpp Manager.cpp Company.cpp ConsoleUI.cpp -o main.exe
.\main.exe
```

To run the automated unit tests directly without launching the interactive menu:

```powershell
.\main.exe --test
```
