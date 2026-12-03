# Employee Project — C++ OOP

A progressive **C++ Object-Oriented Programming (OOP)** learning project built around an `Employee` class, a `Company` manager, and an interactive Windows `ConsoleUI` dashboard.  
The repository is structured in **stages** (tracked with Git tags) to demonstrate and practice core OOP principles step by step—strictly using C-strings (`char*` / `const char*`) and `int` (`1` / `0`) with **no `std::string` and no `bool`**.

---

## Project Structure

- `Employee.h` / `Employee.cpp` — `Employee` class, private nested `projects` struct, Rule of Three, overloaded operators, and non-member helpers
- `Company.h` / `Company.cpp` — `Company` manager class owning a resizable dynamic `Employee*` array (CRUD, search, payroll & project analytics)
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

### Stage 1 ([`stage-1`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-1)) — Classes, Encapsulation, Constructors, Getters & Setters
- **Header / Implementation Separation:** Split class declaration (`Employee.h`) from implementation (`Employee.cpp`).
- **Encapsulation:** Private data members (`ID`, `name`, `salary`) accessed through public getters/setters.
- **Constructors:** Default `Employee()` and parameterized `Employee(int ID, const char name[], int salary)`.
- **Testing:** Initial `<cassert>` checks in `main.cpp`.

---

### Stage 2 ([`stage-2`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-2)) — Dynamic Memory, Composition, Rule of Three & Operator Overloading
- **Dynamic C-Strings & Rule of Three:** Replaced fixed buffers with dynamic `char* name` and `projects* proj` plus custom copy constructor, `operator=`, and destructor.
- **Private Nested `struct projects`:** Encapsulated `projects` inside `Employee` with its own Rule of Three and bounds-checked accessors (`add_project`, `get_project_id`, `get_project_name`, `get_project_location`).
- **Operator Overloading:** `==`, `!=`, `>`, `<`, `>=`, `<=` (salary first, project count tie-breaker), `operator const char*()`, `explicit operator int()`, `+` (member & friend), and prefix/postfix `++`.
- **Non-Member Helpers:** `print_employee`, `fill_employee`, and `total_salaries`.

---

### Stage 3 ([`stage-3`](https://github.com/mohamedyasser8118/Employee_Project_cpp_oop/tree/stage-3)) — Interactive Company HR Dashboard (`ConsoleUI` + `Company`)

#### Why Option 3 (Dedicated Classes)?
Instead of merging `task8_menu.cpp` and `Dynamic_Line_Editor.cpp` into one monolithic `main.cpp` or procedural header, their behaviors were refactored into dedicated OOP classes with clean separation of concerns:
- **`ConsoleUI` (Presentation Layer):** Handles all Windows console rendering, navigation, and input without touching business data.
- **`Company` (Business / Manager Layer):** Manages the dynamic `Employee*` array, duplicate-ID validation, search, payroll, and analytics with zero console I/O.
- **`Employee` (Model Layer):** Unchanged and decoupled from both UI and container logic.

#### Key Features Implemented
- **`ConsoleUI` (`ConsoleUI.h` / `ConsoleUI.cpp`):**
  - **Arrow-key Menu (`showMenu`):** Upgraded `task8_menu.cpp` to use `Up`/`Down`/`Home`/`End` arrows, quick number keys, `Enter`, `ESC`, `gotoxy`, and `SetConsoleTextAttribute` highlighting.
  - **Dynamic Line Editor (`readLine` / `readInt`):** Upgraded `Dynamic_Line_Editor.cpp` to work at any `(x, y)` coordinate with pre-filled editing, `Left`/`Right`/`Home`/`End`, `Insert`/`Overwrite` toggle, `Backspace`/`Delete`, digit-only filtering, and `ESC` cancel.
- **`Company` (`Company.h` / `Company.cpp`):**
  - Dynamic resizable `Employee*` array with full Rule of Three (`Company(const Company&)`, `operator=`, `~Company()`).
  - Add, remove, case-insensitive name search, ID lookup, bonus/increment/affix operations via `Employee` operators, project management, total payroll (`total_salaries`), and Top Performer detection (`operator>`).
- **Interactive Dashboard & Tests (`main.cpp`):**
  - Single-window dashboard where the owner can add, browse, search, modify, compare, and remove employees without leaving the terminal.
  - Removed redundant standalone `task8_menu.cpp` and `Dynamic_Line_Editor.cpp`.
  - Built-in `<cassert>` test suite accessible from the menu or via `.\main.exe --test`.

---

## How to Build & Run

Compile all `.cpp` files together using `g++`:

```powershell
g++ -Wall -Wextra main.cpp Employee.cpp Company.cpp ConsoleUI.cpp -o main.exe
.\main.exe
```

To run the automated unit tests directly without launching the interactive menu:

```powershell
.\main.exe --test
```
