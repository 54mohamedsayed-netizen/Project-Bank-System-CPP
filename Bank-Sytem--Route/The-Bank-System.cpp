/////    BANK SESTEM   ///////
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
#include "FilesHelper.h"
#include "FileManager.h"
using namespace std;
FileManager fileManager;
/////////----------------------------------------------------
void Employee::addClient(Client &client)
{
    client.setId(FilesHelper::getLast("LastClientId.txt") + 1);
    fileManager.addClient(client);
    cout << "Client added with ID " << client.getId() << endl;
}
Client *Employee::searchClient(int id)
{
    for (auto &c : allClients)
        if (c.getId() == id)
            return &c;
    return NULL;
}
void Employee::listClient()
{
    if (allClients.empty())
    {
        cout << "No clients.\n";
        return;
    }
    for (auto &c : allClients)
        c.display();
}
void Employee::editClient(int id, string name, string password, double balance)
{
    Client *c = searchClient(id);
    if (!c)
    {
        cout << "Client not found.\n";
        return;
    }
    c->setName(name);
    c->setPassword(password);
    c->setBalance(balance);
    fileManager.updateClient(*c);
    cout << "Client updated.\n";
}
/////////----------------------------------------------------
void Admin::addEmployee(Employee &employee)
{
    employee.setId(FilesHelper::getLast("LastEmployeeId.txt") + 1);
    fileManager.addEmployee(employee);
    cout << "Employee added with ID " << employee.getId() << endl;
}
Employee *Admin::searchEmployee(int id)
{
    for (auto &e : allEmployees)
        if (e.getId() == id)
            return &e;
    return NULL;
}
void Admin::editEmployee(int id, string name, string password, double salary)
{
    Employee *e = searchEmployee(id);
    if (!e)
    {
        cout << "Employee not found.\n";
        return;
    }
    e->setName(name);
    e->setPassword(password);
    e->setSalary(salary);
    fileManager.updateEmployee(*e);
    cout << "Employee updated.\n";
}
void Admin::listEmployee()
{
    if (allEmployees.empty())
    {
        cout << "No employees.\n";
        return;
    }
    for (auto &e : allEmployees)
        e.display();
}
class Input
{
public:
    static int readInt(const string &msg)
    {
        int x;
        cout << msg;
        while (!(cin >> x))
        {
            if (cin.eof())
                exit(0);
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number: ";
        }
        return x;
    }
    static double readDouble(const string &msg)
    {
        double x;
        cout << msg;
        while (!(cin >> x))
        {
            if (cin.eof())
                exit(0);
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number: ";
        }
        return x;
    }
    static string readName()
    {
        string s;
        cout << "Name (3-20 letters only): ";
        while (!(cin >> s) || !Validation::isValidName(s))
        {
            if (cin.eof())
                exit(0);
            cout << "Invalid name. Try again (3-20 letters only): ";
        }
        return s;
    }
    static string readPassword()
    {
        string s;
        cout << "Password (8-20 chars, no spaces): ";
        while (!(cin >> s) || !Validation::isValidPassword(s))
        {
            if (cin.eof())
                exit(0);
            cout << "Invalid password. Try again (8-20 chars, no spaces): ";
        }
        return s;
    }
};
class ClientManager
{
public:
    static void printClientMenu()
    {
        cout << "\n===== Client Menu =====\n";
        cout << "1) Display my info\n";
        cout << "2) Check balance\n";
        cout << "3) Deposit\n";
        cout << "4) Withdraw\n";
        cout << "5) Update password\n";
        cout << "6) Logout\n";
    }
    static void updatePassword(Person *person)
    {
        string p = Input::readPassword();
        person->setPassword(p);
        cout << "Password updated.\n";
    }
    static Client *login(int id, string password)
    {
        for (auto &c : allClients)
            if (c.getId() == id && c.getPassword() == password)
                return &c;
        return nullptr;
    }
    static bool clientOptions(Client *client)
    {
        printClientMenu();
        int choice = Input::readInt("Your choice: ");
        switch (choice)
        {
        case 1:
            client->display();
            break;
        case 2:
            cout << "Balance: " << client->getBalance() << endl;
            break;
        case 3:
        {
            double amount = Input::readDouble("Amount to deposit: ");
            if (amount <= 0)
            {
                cout << "Invalid amount.\n";
                break;
            }
            client->setBalance(client->getBalance() + amount);
            fileManager.updateClient(*client);
            cout << "Done. New balance: " << client->getBalance() << endl;
            break;
        }
        case 4:
        {
            double amount = Input::readDouble("Amount to withdraw: ");
            if (amount <= 0 || amount > client->getBalance())
            {
                cout << "Invalid amount or insufficient balance.\n";
                break;
            }
            client->setBalance(client->getBalance() - amount);
            fileManager.updateClient(*client);
            cout << "Done. New balance: " << client->getBalance() << endl;
            break;
        }
        case 5:
            updatePassword(client);
            fileManager.updateClient(*client);
            break;
        case 6:
            return false;
        default:
            cout << "Invalid choice.\n";
        }
        return true;
    }
};
class EmployeeManager
{
public:
    static void printEmployeMenu()
    {
        cout << "\n===== Employee Menu =====\n";
        cout << "1) Add new client\n";
        cout << "2) List all clients\n";
        cout << "3) Search for client\n";
        cout << "4) Edit client info\n";
        cout << "5) Update my password\n";
        cout << "6) Logout\n";
    }
    static void newClient(Employee *employee)
    {
        string name = Input::readName();
        string pass = Input::readPassword();
        double balance = Input::readDouble("Initial balance: ");
        Client c(0, name, pass, balance);
        employee->addClient(c);
    }
    static void listAllClients(Employee *employee)
    {
        employee->listClient();
    }
    static void searchForClient(Employee *employee)
    {
        int id = Input::readInt("Client ID: ");
        Client *c = employee->searchClient(id);
        if (c)
            c->display();
        else
            cout << "Client not found.\n";
    }
    static void editClientInfo(Employee *employee)
    {
        int id = Input::readInt("Client ID: ");
        if (!employee->searchClient(id))
        {
            cout << "Client not found.\n";
            return;
        }
        string name = Input::readName();
        string pass = Input::readPassword();
        double balance = Input::readDouble("New balance: ");
        employee->editClient(id, name, pass, balance);
    }
    static Employee *login(int id, string password)
    {
        for (auto &e : allEmployees)
            if (e.getId() == id && e.getPassword() == password)
                return &e;
        return nullptr;
    }
    static bool employeeOptions(Employee *employee)
    {
        printEmployeMenu();
        int choice = Input::readInt("Your choice: ");
        switch (choice)
        {
        case 1:
            newClient(employee);
            break;
        case 2:
            listAllClients(employee);
            break;
        case 3:
            searchForClient(employee);
            break;
        case 4:
            editClientInfo(employee);
            break;
        case 5:
            ClientManager::updatePassword(employee);
            fileManager.updateEmployee(*employee);
            break;
        case 6:
            return false;
        default:
            cout << "Invalid choice.\n";
        }
        return true;
    }
};
class AdminManager
{
public:
    static void printAdminMenu()
    {
        cout << "\n===== Admin Menu =====\n";
        cout << "1) Add new client\n";
        cout << "2) List all clients\n";
        cout << "3) Search for client\n";
        cout << "4) Edit client info\n";
        cout << "5) Add new employee\n";
        cout << "6) List all employees\n";
        cout << "7) Search for employee\n";
        cout << "8) Edit employee info\n";
        cout << "9) Update my password\n";
        cout << "10) Logout\n";
    }
    static void newEmployee(Admin *admin)
    {
        string name = Input::readName();
        string pass = Input::readPassword();
        double salary = Input::readDouble("Salary: ");
        Employee e(0, name, pass, salary);
        admin->addEmployee(e);
    }
    static void searchForEmployee(Admin *admin)
    {
        int id = Input::readInt("Employee ID: ");
        Employee *e = admin->searchEmployee(id);
        if (e)
            e->display();
        else
            cout << "Employee not found.\n";
    }
    static void editEmployeeInfo(Admin *admin)
    {
        int id = Input::readInt("Employee ID: ");
        if (!admin->searchEmployee(id))
        {
            cout << "Employee not found.\n";
            return;
        }
        string name = Input::readName();
        string pass = Input::readPassword();
        double salary = Input::readDouble("New salary: ");
        admin->editEmployee(id, name, pass, salary);
    }
    static Admin *login(int id, string password)
    {
        for (auto &a : allAdmins)
            if (a.getId() == id && a.getPassword() == password)
                return &a;
        return nullptr;
    }
    static bool AdminOptions(Admin *admin)
    {
        printAdminMenu();
        int choice = Input::readInt("Your choice: ");
        switch (choice)
        {
        case 1:
            EmployeeManager::newClient(admin);
            break;
        case 2:
            EmployeeManager::listAllClients(admin);
            break;
        case 3:
            EmployeeManager::searchForClient(admin);
            break;
        case 4:
            EmployeeManager::editClientInfo(admin);
            break;
        case 5:
            newEmployee(admin);
            break;
        case 6:
            admin->listEmployee();
            break;
        case 7:
            searchForEmployee(admin);
            break;
        case 8:
            editEmployeeInfo(admin);
            break;
        case 9:
            ClientManager::updatePassword(admin);
            fileManager.updateAdmin(*admin);
            break;
        case 10:
            return false;
        default:
            cout << "Invalid choice.\n";
        }
        return true;
    }
};
class Screens
{
public:
    static void bankName()
    {
        cout << "=============================\n";
        cout << "=======| BANK SYSTEM |=======\n";
        cout << "=============================\n";
    }
    static void welcome()
    {
        cout << "Welcome! Please login to continue.\n";
    }
    static void loginOptions()
    {
        cout << "\nLogin as:\n";
        cout << "1) Client\n";
        cout << "2) Employee\n";
        cout << "3) Admin\n";
        cout << "4) Exit\n";
    }
    static int loginAs()
    {
        while (true)
        {
            loginOptions();
            int c = Input::readInt("Your choice: ");
            if (c >= 1 && c <= 4)
                return c;
            invalid(c);
        }
    }
    static void invalid(int c)
    {
        cout << "Invalid choice: " << c << ". Please choose from 1 to 4.\n";
    }
    static void logout()
    {
        cout << "Logged out successfully.\n";
    }
    static void loginScreen(int c)
    {
        int id = Input::readInt("ID: ");
        cout << "Password: ";
        string password;
        cin >> password;
        if (c == 1)
        {
            Client *client = ClientManager::login(id, password);
            if (!client)
            {
                cout << "Wrong ID or password.\n";
                return;
            }
            while (ClientManager::clientOptions(client))
                ;
            logout();
        }
        else if (c == 2)
        {
            Employee *employee = EmployeeManager::login(id, password);
            if (!employee)
            {
                cout << "Wrong ID or password.\n";
                return;
            }
            while (EmployeeManager::employeeOptions(employee))
                ;
            logout();
        }
        else if (c == 3)
        {
            Admin *admin = AdminManager::login(id, password);
            if (!admin)
            {
                cout << "Wrong ID or password.\n";
                return;
            }
            while (AdminManager::AdminOptions(admin))
                ;
            logout();
        }
    }
    static void runApp()
    {
        fileManager.getAllClients();
        fileManager.getAllEmployees();
        fileManager.getAllAdmins();
        if (allAdmins.empty())
        {
            fileManager.addAdmin(Admin(FilesHelper::getLast("LastAdminId.txt") + 1, "admin", "admin1234", 30000));
            cout << "Default admin created: ID = 1, password = admin1234\n";
        }
        bankName();
        welcome();
        while (true)
        {
            int c = loginAs();
            if (c == 4)
                break;
            loginScreen(c);
        }
        cout << "Goodbye!\n";
    }
};


int main()
{
    Screens::runApp();
        fileManager.getAllClients();
        fileManager.getAllEmployees();
        fileManager.getAllAdmins();
        fileManager.removeAllClients();
        fileManager.removeAllEmployees();
        fileManager.removeAllAdmins();
        if (allAdmins.empty())
        {
            fileManager.addAdmin(Admin(FilesHelper::getLast("LastAdminId.txt") + 1, "sayed", "9481234", 23000));
        }
        Admin admin = allAdmins[0];
        Employee e1(0, "pasem", "87654321", 14000);
        Employee e2(0, "sama", "11223344", 15000);
        admin.addEmployee(e1);
        admin.addEmployee(e2);
        Employee emp = allEmployees[0];
        Client c1(0, "ahmed", "23434567", 11000);
        Client c2(0, "mohamed", "93452367", 12000);
        emp.addClient(c1);
        emp.addClient(c2);
        cout << "--- Employees ---\n";
        admin.listEmployee();
        cout << "--- Clients ---\n";
        emp.listClient();
    return 0;
}

/////----------------------------------------------------------

// int main()
// {
// emp.listClient();
// admin.listEmployee();
// fileManager.removeAllClients();
// emp.listClient();
// fileManager.getAllClients();
// fileManager.getAllEmployees();
// fileManager.getAllAdmins();
// fileManager.addAdmin(Admin(FilesHelper::getLast("LastAdminId.txt") + 1,"tarek", "4321", 23000));
// fileManager.addClient(Client(FilesHelper::getLast("LastClientId.txt") + 1,"ahmed", "234567", 11000));
// fileManager.addClient(Client(FilesHelper::getLast("LastClientId.txt") + 1,"mohamed", "234567", 12000));
// fileManager.addEmployee(Employee(FilesHelper::getLast("LastEmployeeId.txt") + 1,"pasem", "87654321", 14000));
// fileManager.addAdmin(Admin(FilesHelper::getLast("LastAdminId.txt") + 1,"eslam", "3456", 23000));
// Client* found = emp.searchClient(2);
// if (found) found->display();
// else cout << "Not found\n";
// emp.editClient(1, "ahmed", "newpass99", 15000);
// admin.editEmployee(2, "khaled", "newpass88", 20000);
// Employee* e = admin.searchEmployee(1);
// if (e) {
//     e->setSalary(18000);
//     fileManager.updateEmployee(*e);
// }
// Client* c = emp.searchClient(2);
// if (c) {
//     c->setBalance(99999);
//     fileManager.updateClient(*c);
// int role;
// do {
//     cout << "{ === Bank System }===\n [1]-Client \n [2]-Employee \n [3]-Admin \n [0]-Exit\n ";
//     cin >> role;
//     if (role < 1 || role > 3) continue;
//     int id; string pass;
//     cout << "ID: "; cin >> id;
//     cout << "Password: "; cin >> pass;
//     if (role == 1)
//     {
//         bool ok = false;
//         for (auto& c : allClients)
//         if (c.getId() == id && c.getPassword() == pass)
//             {
//             clientMenu(c);
//             ok = true;
//             break;
//         }
//         if (!ok) cout << "Wrong ID or password.\n";
//     }
//     else if (role == 2)
//     {
//         bool ok = false;
//         for (auto& e : allEmployees)
//         if (e.getId() == id && e.getPassword() == pass)
//         {
//             employeeMenu(e);
//             ok = true;
//             break;
//         }
//         if (!ok) cout << "Wrong ID or password.\n";
//     }
//     else if(role==3)
//     {
//         bool ok = false;
//         for (auto& a : allAdmins)
//         if (a.getId() == id && a.getPassword() == pass)
//         {
//             adminMenu(a);
//             ok = true;
//             break;
//         }
//         if (!ok) cout << "Wrong ID or password.\n";
//     }
// }
// while (role != 0);
//     return 0;
// }
