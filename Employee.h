#pragma once
using namespace std;

class Employee{
private:
        int ID;
        char name[100];
        int salary;
public:
        Employee();
        Employee(int ID, const char name[], int salary);
        int getID();
        char* getName();
        int getSalary();
        void setID(int id);
        void setName(const char name[]);
        void setSalary(int salary);
        void printEmployee();
        // Employee comparesalary(Employee e); 
};