#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "Person.h"
#include "Client.h"
#include <iostream>
using namespace std;
/// @brief 
class Employee : public Person {
protected:
    double salary;
public:
    Employee(int id = 0, string n = "", string p = "", double s = 0) : Person(id, n, p), salary(s) {}
    double getSalary() const { return salary; }
    void setSalary(double s) { salary = s; }
    void display() const {
        cout << "ID: " << id << " | Name: " << name << " | Salary: " << salary << endl;
    }

    void addClient(Client& client);
    Client* searchClient(int id);
    void listClient();
    void editClient(int id, string name, string password, double balance);
};

#endif // EMPLOYEE_H
