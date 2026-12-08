#ifndef FILESHELPER_H
#define FILESHELPER_H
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
using namespace std;
class FilesHelper {
public:
    static void saveLast(string fileName, int id) {
        ofstream f(fileName);
        f << id;
    }
    static int getLast(string fileName) {
        ifstream f(fileName);
        int id = 0;
        if (f >> id) return id;
        return 0;
    }
    static void saveClient(Client c) 
    {
        ofstream f("Clients.txt", ios::app);
        f << c.getId() << "|" << c.getName() << "|" << c.getPassword() << "|" << c.getBalance() << "\n";

        saveLast("LastClientId.txt", c.getId());
    }
    static void saveEmployee(string fileName, string lastIdFile, Employee e) 
    {
        ofstream f(fileName, ios::app);
        f << e.getId() << "|" << e.getName() << "|" << e.getPassword() << "|" << e.getSalary() << "\n";

        saveLast(lastIdFile, e.getId());
    }
    static void fetchClients() {
        allClients.clear();
        ifstream f("Clients.txt");
        string line;
        while (getline(f, line))
            if (!line.empty()) allClients.push_back(Parser::parseToClient(line));
    }
    static void fetchEmployees() {
        allEmployees.clear();
        ifstream f("Employee.txt");
        string line;
        while (getline(f, line))
            if (!line.empty()) allEmployees.push_back(Parser::parseToEmployee(line));
    }
    static void fetchAdmins() {
        allAdmins.clear();
        ifstream f("Admin.txt");
        string line;
        while (getline(f, line))
            if (!line.empty()) allAdmins.push_back(Parser::parseToAdmin(line));
    }
    static void clearFile(string fileName, string lastIdFile) {
        ofstream f(fileName, ios::trunc);
        saveLast(lastIdFile, 0);
    }
};

#endif // FILESHELPER_H
