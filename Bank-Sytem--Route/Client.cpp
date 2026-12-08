
// ---------- مساعد لقراءة المدخلات بأمان (مش مطلوب في الورقة) ----------

// me
// class Input {

//     static int readInt(const string& msg)
//     static double readDouble(const string& msg)
//     static string readName()
//     static string readPassword()
// }

class Input {
public:
    static int readInt(const string& msg) {
        int x;
        cout << msg;
        while (!(cin >> x)) {
            if (cin.eof()) exit(0);
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number: ";
        }
        return x;
    }
    static double readDouble(const string& msg) {
        double x;
        cout << msg;
        while (!(cin >> x)) {
            if (cin.eof()) exit(0);
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number: ";
        }
        return x;
    }
    static string readName() {
        string s;
        cout << "Name (3-20 letters only): ";
        while (!(cin >> s) || !Validation::isValidName(s)) {
            if (cin.eof()) exit(0);
            cout << "Invalid name. Try again (3-20 letters only): ";
        }
        return s;
    }
    static string readPassword() {
        string s;
        cout << "Password (8-20 chars, no spaces): ";
        while (!(cin >> s) || !Validation::isValidPassword(s)) {
            if (cin.eof()) exit(0);
            cout << "Invalid password. Try again (8-20 chars, no spaces): ";
        }
        return s;
    }
};









// ahmed khaled
// class ClientManage
// {

//     static void printClientMenu()
//     static void updatePassword(Person* person)
//     static Client* login(int id, string password)
// }
//  Hossam
// {

//     static bool clientOptions(Client* client)
// }
class ClientManager {
public:
    static void printClientMenu() {
        cout << "\n===== Client Menu =====\n";
        cout << "1) Display my info\n";
        cout << "2) Check balance\n";
        cout << "3) Deposit\n";
        cout << "4) Withdraw\n";
        cout << "5) Update password\n";
        cout << "6) Logout\n";
    }

   
    static void updatePassword(Person* person) {
        string p = Input::readPassword();
        person->setPassword(p);
        cout << "Password updated.\n";
    }

    static Client* login(int id, string password) {
        for (auto& c : allClients)
            if (c.getId() == id && c.getPassword() == password)
                return &c;
        return nullptr;
    }

//////--------------------------------------------------

    static bool clientOptions(Client* client) {
        printClientMenu();
        int choice = Input::readInt("Your choice: ");
        switch (choice) {
        case 1:
            client->display();
            break;
        case 2:
            cout << "Balance: " << client->getBalance() << endl;
            break;
        case 3: {
            double amount = Input::readDouble("Amount to deposit: ");
            if (amount <= 0) { cout << "Invalid amount.\n"; break; }
            client->setBalance(client->getBalance() + amount);
            fileManager.updateClient(*client);
            cout << "Done. New balance: " << client->getBalance() << endl;
            break;
        }
        case 4: {
            double amount = Input::readDouble("Amount to withdraw: ");
            if (amount <= 0 || amount > client->getBalance()) {
                cout << "Invalid amount or insufficient balance.\n"; break;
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











Omar Abdalla
class EmployeeManager{
    static void printEmployeMenu() 
    static void newClient(Employee* employee)
    static void listAllClients(Employee* employee)
    static void searchForClient(Employee* employee)
}
ahmed gomaa
{
    static void editClientInfo(Employee* employee)
    static Employee* login(int id, string password)
    static bool employeeOptions(Employee* employee)

}




class EmployeeManager {
public:
    static void printEmployeMenu() {
        cout << "\n===== Employee Menu =====\n";
        cout << "1) Add new client\n";
        cout << "2) List all clients\n";
        cout << "3) Search for client\n";
        cout << "4) Edit client info\n";
        cout << "5) Update my password\n";
        cout << "6) Logout\n";
    }

    static void newClient(Employee* employee) {
        string name = Input::readName();
        string pass = Input::readPassword();
        double balance = Input::readDouble("Initial balance: ");
        Client c(0, name, pass, balance);
        employee->addClient(c);
    }

    static void listAllClients(Employee* employee) {
        employee->listClient();
    }

    static void searchForClient(Employee* employee) {
        int id = Input::readInt("Client ID: ");
        Client* c = employee->searchClient(id);
        if (c) c->display();
        else cout << "Client not found.\n";
    }
//------------------------------------------------------------------



    static void editClientInfo(Employee* employee) {
        int id = Input::readInt("Client ID: ");
        if (!employee->searchClient(id)) { cout << "Client not found.\n"; return; }
        string name = Input::readName();
        string pass = Input::readPassword();
        double balance = Input::readDouble("New balance: ");
        employee->editClient(id, name, pass, balance);
    }

    static Employee* login(int id, string password) {
        for (auto& e : allEmployees)
            if (e.getId() == id && e.getPassword() == password)
                return &e;
        return nullptr;
    }

    static bool employeeOptions(Employee* employee) {
        printEmployeMenu();
        int choice = Input::readInt("Your choice: ");
        switch (choice) {
        case 1: newClient(employee); break;
        case 2: listAllClients(employee); break;
        case 3: searchForClient(employee); break;
        case 4: editClientInfo(employee); break;
        case 5:
            ClientManager::updatePassword(employee);
            fileManager.updateEmployee(*employee);
            break;
        case 6: return false;
        default: cout << "Invalid choice.\n";
        }
        return true;
    }
};








// marwan adell
// class AdminManager
// {
//     static void printAdminMenu()
//     static void newEmployee(Admin* admin)
//     static void searchForEmployee(Admin* admin)
//     static void editEmployeeInfo(Admin* admin)
// }
// mohamed ayman
// {

//     static Admin* login(int id, string password)
//     static bool AdminOptions(Admin* admin)
    
// }

  
  

  class AdminManager {
public:

static void printAdminMenu() {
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

    static void newEmployee(Admin* admin) {
        string name = Input::readName();
        string pass = Input::readPassword();
        double salary = Input::readDouble("Salary: ");
        Employee e(0, name, pass, salary);
        admin->addEmployee(e);
    }

    static void searchForEmployee(Admin* admin) {
        int id = Input::readInt("Employee ID: ");
        Employee* e = admin->searchEmployee(id);
        if (e) e->display();
        else cout << "Employee not found.\n";
    }

    static void editEmployeeInfo(Admin* admin) {
        int id = Input::readInt("Employee ID: ");
        if (!admin->searchEmployee(id)) { cout << "Employee not found.\n"; return; }
        string name = Input::readName();
        string pass = Input::readPassword();
        double salary = Input::readDouble("New salary: ");
        admin->editEmployee(id, name, pass, salary);
    }
    //////------------------------------------------------------------
    // marwan
    
    static Admin* login(int id, string password) {
        for (auto& a : allAdmins)
            if (a.getId() == id && a.getPassword() == password)
                return &a;
        return nullptr;
    }

    static bool AdminOptions(Admin* admin) {
        printAdminMenu();
        int choice = Input::readInt("Your choice: ");
        switch (choice) {
   
        case 1: EmployeeManager::newClient(admin); break;
        case 2: EmployeeManager::listAllClients(admin); break;
        case 3: EmployeeManager::searchForClient(admin); break;
        case 4: EmployeeManager::editClientInfo(admin); break;
        case 5: newEmployee(admin); break;
        case 6: admin->listEmployee(); break;
        case 7: searchForEmployee(admin); break;
        case 8: editEmployeeInfo(admin); break;
        case 9:
            ClientManager::updatePassword(admin);
            fileManager.updateAdmin(*admin);
            break;
        case 10: return false;
        default: cout << "Invalid choice.\n";
        }
        return true;
    }
};

















class Screens{
    static void bankName()
    static void welcome() 
    static void loginOptions()
    static int loginAs()
    static void invalid(int c)
    static void logout()
    static void loginScreen(int c) 
    static void runApp()
}




// ---------- 4) Screens ----------
class Screens {
public:
    static void bankName() {
        cout << "=============================\n";
        cout << "======| BANK SYSTEM |========\n";
        cout << "=============================\n";
    }

    static void welcome() {
        cout << "Welcome! Please login to continue.\n";
    }

    static void loginOptions() {
        cout << "\nLogin as:\n";
        cout << "1) Client\n";
        cout << "2) Employee\n";
        cout << "3) Admin\n";
        cout << "4) Exit\n";
    }

    static int loginAs() {
        while (true) {
            loginOptions();
            int c = Input::readInt("Your choice: ");
            if (c >= 1 && c <= 4) return c;
            invalid(c);
        }
    }

    static void invalid(int c) {
        cout << "Invalid choice: " << c << ". Please choose from 1 to 4.\n";
    }

    static void logout() {
        cout << "Logged out successfully.\n";
    }

    static void loginScreen(int c) {
        int id = Input::readInt("ID: ");
        cout << "Password: ";
        string password;
        cin >> password;

        if (c == 1) {
            Client* client = ClientManager::login(id, password);
            if (!client) { cout << "Wrong ID or password.\n"; return; }
            while (ClientManager::clientOptions(client));
            logout();
        }
        else if (c == 2) {
            Employee* employee = EmployeeManager::login(id, password);
            if (!employee) { cout << "Wrong ID or password.\n"; return; }
            while (EmployeeManager::employeeOptions(employee));
            logout();
        }
        else if (c == 3) {
            Admin* admin = AdminManager::login(id, password);
            if (!admin) { cout << "Wrong ID or password.\n"; return; }
            while (AdminManager::AdminOptions(admin));
            logout();
        }
    }

    static void runApp() {
       
        fileManager.getAllClients();
        fileManager.getAllEmployees();
        fileManager.getAllAdmins();

        
        if (allAdmins.empty()) {
            fileManager.addAdmin(Admin(FilesHelper::getLast("LastAdminId.txt") + 1, "admin", "admin1234", 30000));
            cout << "Default admin created: ID = 1, password = admin1234\n";
        }

        bankName();
        welcome();

        while (true) {
            int c = loginAs();
            if (c == 4) break;
            loginScreen(c);
        }
        cout << "Goodbye!\n";
    }
};
