/* --- Parser.h --- */

/* ------------------------------------------
Author: Mohamed
Date: 10/13/2026
------------------------------------------ */

#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
using namespace std;
/// @brief 
vector<Client> allClients;
vector<Employee> allEmployees;
vector<Admin> allAdmins;
class Parser {
public:
    static vector<string> split(string line) {
        vector<string> parts;
        stringstream ss(line);
        string item;
        while (getline(ss, item, '|')) parts.push_back(item);
        return parts;
    }
    static Client parseToClient(string line) {
        vector<string> p = split(line);
        return Client(stoi(p[0]), p[1], p[2], stod(p[3]));
    }
    static Employee parseToEmployee(string line) {
        vector<string> p = split(line);
        return Employee(stoi(p[0]), p[1], p[2], stod(p[3]));
    }
    static Admin parseToAdmin(string line) {
        vector<string> p = split(line);
        return Admin(stoi(p[0]), p[1], p[2], stod(p[3]));
    }
};


#endif // PARSER_H
