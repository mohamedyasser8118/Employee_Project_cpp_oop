#include <iostream>
#include "Employee.h"
#include <cstring>
#include <math.h>
using namespace std;

Employee::Employee(){
    this->ID=0;
    this->name[0]='\0';
    this->salary=0;
}
Employee::Employee(int ID, const char name[], int salary){
    this->ID=ID;
    strcpy(this->name,name);
    this->salary=salary;
}
void Employee::setID(int id){
    this->ID=id;
}
void Employee::setName(const char name[]){
    strcpy(this->name, name);
}
void Employee::setSalary(int salary){
    this->salary=salary;
}
int Employee::getID(){
    return this->ID;
}
char* Employee::getName(){
    return this->name;
}
int Employee::getSalary(){
    return this->salary;
}
void Employee::printEmployee(){
    cout <<"ID : "<<this->getID()<<" Name : "<<this->getName()<<" Salary : "<<this->getSalary() << endl;
}
// Employee Employee::comparesalary(Employee e){
//     max(this->salary,e.getSalary());
//     return Employee 
// }
       



