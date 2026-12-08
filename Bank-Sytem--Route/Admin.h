#ifndef ADMIN_H
#define ADMIN_H

#include <iostream>
#include <string>
#include "Employee.h"
using namespace std;
/// @brief 
class Admin : public Employee {
public:
    Admin(int id = 0, string n = "", string p = "", double s = 0) : Employee(id, n, p, s) {}

    void addEmployee(Employee& employee);
    Employee* searchEmployee(int id);
    void editEmployee(int id, string name, string password, double salary);
    void listEmployee();
   
};


#endif // ADMIN_H
