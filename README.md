# Employee Project — C++ OOP

A progressive **C++ Object-Oriented Programming (OOP)** learning project built around an `Employee` class.  
The repository is structured in **stages** (tracked with Git tags) to demonstrate and practice core OOP principles step by step.

---

## Project Structure

- `Employee.h` — Class declaration (interface) for `Employee`
- `Employee.cpp` — Member function implementations
- `main.cpp` — Test cases and assertions exercising constructors, setters, getters, and printing
- `.gitignore` — Excludes compiled binaries (`*.exe`, `*.o`, `*.out`)

---

## Progress & Stages

### Stage 1 (`stage-1`) — Classes, Encapsulation, Constructors, Getters & Setters
What has been implemented so far:
- **Header / Implementation Separation:** Split class declaration (`Employee.h`) from implementation (`Employee.cpp`).
- **Encapsulation:** Private data members (`ID`, `name[100]`, `salary`) accessed through public methods.
- **Constructors:**
  - Default constructor `Employee()` initializing default values (`0`, `""`, `0`).
  - Parameterized constructor `Employee(int ID, const char name[], int salary)`.
- **Getters & Setters:** `getID()`, `getName()`, `getSalary()`, `setID()`, `setName()`, `setSalary()`.
- **Display Method:** `printEmployee()` to output employee details.
- **Testing:** `main.cpp` runs test cases with `<cassert>` to verify default construction, parameterized construction, and updates via setters.

### Upcoming Stages
- Object-to-object operations (e.g., comparing employee salaries)
- Additional OOP concepts as the project evolves (e.g., destructors, static members, operator overloading, inheritance, polymorphism)

---

## How to Build & Run

Compile all `.cpp` files together using `g++`:

```powershell
g++ -Wall -Wextra main.cpp Employee.cpp -o main.exe
.\main.exe
```
