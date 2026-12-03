#include <iostream>
#include <cstring>
#include <cassert>
#include "Employee.h"
using namespace std;

// Entry point: tests all Employee constructors, setters, getters, and printEmployee()
int main() {
    // 1. Parameterized constructor + getters + printEmployee
    Employee e1(1, "mo", 1000);
    cout << "e1 (parameterized): ";
    e1.printEmployee();
    cout << endl;
    // Runtime assertions: abort with file/line info if any value mismatches
    assert(e1.getID() == 1);
    assert(strcmp(e1.getName(), "mo") == 0);
    assert(e1.getSalary() == 1000);

    // 2. Default constructor + getters + printEmployee
    Employee e2;
    cout << "e2 (default): ";
    e2.printEmployee();
    cout << endl;
    assert(e2.getID() == 0);
    assert(strcmp(e2.getName(), "") == 0);
    assert(e2.getSalary() == 0);

    // 3. All setters (setID, setName, setSalary) + getters + printEmployee
    Employee e3;
    e3.setID(3);
    e3.setName("Ali");
    e3.setSalary(5000);
    cout << "e3 (after setters): ";
    e3.printEmployee();
    cout << endl;
    assert(e3.getID() == 3);
    assert(strcmp(e3.getName(), "Ali") == 0);
    assert(e3.getSalary() == 5000);

    // 4. Updating an existing object with setters
    e1.setID(10);
    e1.setName("Sara");
    e1.setSalary(7500);
    cout << "e1 (updated): ";
    e1.printEmployee();
    cout << endl;
    assert(e1.getID() == 10);
    assert(strcmp(e1.getName(), "Sara") == 0);
    assert(e1.getSalary() == 7500);

    // 5. Direct getter output test
    cout << "Getters check -> ID: " << e1.getID()
         << ", Name: " << e1.getName()
         << ", Salary: " << e1.getSalary() << endl;

    cout << "All Employee tests passed!" << endl;
    return 0;
}
