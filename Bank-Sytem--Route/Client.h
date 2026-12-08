#ifndef CLIENT_H
#define CLIENT_H

#include "Person.h"
#include <string>
#include <iostream>
using namespace std;
/// @brief
class Client : public Person {
    double balance;
public:
    Client(int id = 0, string n = "", string p = "", double b = 0): Person(id, n, p), balance(b) {}
    double getBalance() const { return balance; }
    void setBalance(double b) { balance = b; }
    void display() const {
        cout << "ID: " << id << " | Name: " << name << " | Balance: " << balance << endl;
    }

};


#endif // CLIENT_H
