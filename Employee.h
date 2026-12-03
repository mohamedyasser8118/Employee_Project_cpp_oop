#pragma once
using namespace std;

// Represents an employee record with encapsulated ID, name, and salary.
class Employee{
private:
        // Encapsulated data members (only accessible through public methods)
        int ID;
        char name[100];
        int salary;
public:
        // Constructors
        Employee();
        Employee(int ID, const char name[], int salary);

        // Getters (read-only accessors)
        int getID();
        char* getName();
        int getSalary();

        // Setters (mutators)
        void setID(int id);
        void setName(const char name[]);
        void setSalary(int salary);

        // Display employee details
        void printEmployee();
        // Employee comparesalary(Employee e); 
};