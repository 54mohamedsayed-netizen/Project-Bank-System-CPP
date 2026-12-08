#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "Person.h"
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
#include "Parser.h"
#include "DataSourceInterface.h"
#include "FilesHelper.h"
using namespace std;
/// @brief 
class FileManager : public DataSourceInterface {
    void rewriteClients() {
        ofstream f("Clients.txt", ios::trunc);
        for (auto& c : allClients)
            f << c.getId() << "|" << c.getName() << "|"<< c.getPassword() << "|" << c.getBalance() << "\n";
    }
    void rewriteEmployees() {
        ofstream f("Employee.txt", ios::trunc);
        for (auto& e : allEmployees)
            f << e.getId() << "|" << e.getName() << "|" << e.getPassword() << "|" << e.getSalary() << "\n";
    }
    void rewriteAdmins() {
        ofstream f("Admin.txt", ios::trunc);
        for (auto& a : allAdmins)
            f << a.getId() << "|" << a.getName() << "|" << a.getPassword() << "|" << a.getSalary() << "\n";
    }


public:


    void addClient(Client obj) override {
        FilesHelper::saveClient(obj);
        allClients.push_back(obj);
    }
    void addEmployee(Employee obj) override {
        FilesHelper::saveEmployee("Employee.txt", "LastEmployeeId.txt", obj);
        allEmployees.push_back(obj);
    }
    void addAdmin(Admin obj) override {
        FilesHelper::saveEmployee("Admin.txt", "LastAdminId.txt", obj);
        allAdmins.push_back(obj);
    }


    void getAllClients() override { FilesHelper::fetchClients(); }
    void getAllEmployees() override { FilesHelper::fetchEmployees(); }
    void getAllAdmins() override { FilesHelper::fetchAdmins(); }



    void removeAllClients() override {
        FilesHelper::clearFile("Clients.txt", "LastClientId.txt");
        allClients.clear();
    }
    void removeAllEmployees() override {
        FilesHelper::clearFile("Employee.txt", "LastEmployeeId.txt");
        allEmployees.clear();
    }
    void removeAllAdmins() override {
        FilesHelper::clearFile("Admin.txt", "LastAdminId.txt");
        allAdmins.clear();
    }



    void updateClient(Client c) {
        for (auto& x : allClients)
            if (x.getId() == c.getId()) { x = c; break; }
        rewriteClients();
    }
    void updateEmployee(Employee e) {
        for (auto& x : allEmployees)
            if (x.getId() == e.getId()) { x = e; break; }
        rewriteEmployees();
    }
    void updateAdmin(Admin a) {
        for (auto& x : allAdmins)
            if (x.getId() == a.getId()) { x = a; break; }
        rewriteAdmins();
    }
};

#endif // FILEMANAGER_H
