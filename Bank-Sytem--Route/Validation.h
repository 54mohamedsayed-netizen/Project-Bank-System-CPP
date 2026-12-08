#ifndef VALIDATION_H
#define VALIDATION_H

#include <iostream>
using namespace std;
/// @brief 
class Validation {
public:
    static bool isValidName(const string& name)
    {
        if (name.length() < 3 || name.length() > 20)
        {
            return false;
        }
        for (int i = 0; i < name.length(); i++)
        {
            char c = name[i];
            if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')))
            {
                return false;
            }
        }
        return true;
    }
    static bool isValidPassword(const string& password)
    {
        if (password.length() < 8 || password.length() > 20)
        {
            return false;
        }
        for (int i = 0; i < password.length(); i++)
        {
            if (password[i] == ' ')
            {
                return false;
            }
        }
        return true;
    }
};
#endif // VALIDATION_H
