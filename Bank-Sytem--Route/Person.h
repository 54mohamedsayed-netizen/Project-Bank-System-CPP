
#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
#include "Validation.h"
using namespace std;
/// @brief 
class Person:public Validation {
protected:
    int id; string name, password;
public:
    Person(int id = 0, string name = "", string password = "")
        : id(id), name(name), password(password) {}
    int getId() const { return id; }
    string getName() const { return name; }
    string getPassword() const { return password; }
    void setId(int i) { id = i; }
     bool setName(const string& name)
    {
        while (!Validation::isValidName(name))
            return false ;
        this->name = name;
        return true ;
    }
    

    bool setPassword(const string& password)
    {
        if (!Validation::isValidPassword(password))
            return false;
        this->password = password;
        return true;
    }
};
#endif // PERSON_H
