#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "User.h"
#include "Request.h"
#include "Cat.h"
class Admin : public User
{
    string adminId;
public:
    Admin()
    {
    }
    Admin(string _adminId, string _full_name, string _name, string _email, string _pass, string _address) : User(_full_name, _name, _email, _pass, _address)
    {
        adminId = _adminId;
    }
    void Register() override
    {
        ofstream Admin("adminregister.txt", ios::app);
        Admin << adminId << ',' << get_full_name() << ',' << get_username() << ',' << get_email() << ',' << get_password() << ',' << get_address() << endl;
        cout << "Admin successfully registered\n";
        Admin.close();
    }
    void Login() override
    {
        string Username, Pass;
        cout << "Admin Login\n";
        cout << "Enter username\n";
        getline(cin, Username);
        cout << "Enter password\n";
        getline(cin, Pass);
        ifstream Login("adminregister.txt", ios::app);
        string filename, fileUsername, fileemail, filepassword, fileAddress, fileadmin;
        bool found = false;
        int attempts = 0;
        const int maxattempt = 3;
        if (!Login)
        {
            cout << "Error opening file\n";
            return;
        }
        string line;
        while (!found && attempts < maxattempt)
        {
            Login.clear(); // Clear any error flags and reset file position to the beginning
            Login.seekg(0, ios::beg);
            while (getline(Login, line))
            {
                stringstream ss(line);
                // We should read as it was written else it would read things incorrectly
                // so always remember to read it this way....
                getline(ss, adminId, ',');
                getline(ss, filename, ',');
                getline(ss, fileUsername, ',');  // Read username
                getline(ss, fileemail, ',');     // Read email
                getline(ss, filepassword, ',');  // Read password
                getline(ss, fileAddress, ',');
                if (fileUsername == Username && filepassword == Pass)
                {
                    found = true;
                    cout << "Login Successful" << endl;
                    break;
                }
            }
            if (!found)
            {
                attempts++;
                cout << "Invalid username or password. Attempts left: " << (maxattempt - attempts) << endl;
                if (attempts < maxattempt)
                {
                    cout << "Please enter your username: ";
                    getline(cin, Username);
                    cout << "Please enter your password: ";
                    getline(cin, Pass);
                }
            }
        }
        if (!found)
        {
            cout << "\t\t\t\tToo many failed attempts. Exiting...\n";
            exit(1);
        }
        Menu();
    }

    void addCats()
    {
        string cat_id, cat_name, cat_breed, cat_gender, cat_desc;
        int age;
        bool status;
        char decide;
        do
        {
            cout << "Enter cat id\n";
            getline(cin, cat_id);
            cout << "Enter cat name\n";
            getline(cin, cat_name);
            cout << "Enter cat's gender\n";
            getline(cin, cat_gender);
            cout << "Enter cat's age in months\n";
            cin >> age;
            cin.ignore();
            cout << "Enter cat breed\n";
            getline(cin, cat_breed);
            cout << "Enter cat's description\n";
            getline(cin, cat_desc);
            cout << "Enter availability status (1 for true/0 for false)\n";
            cin >> status;
            cin.ignore();
            Cat newCat(cat_id, cat_name, cat_gender, age, cat_breed, cat_desc, status);
            newCat.writeCats();
            cout << "Would you like to add another one? (Y/N)\n";
            cin >> decide;
            cin.ignore();
        } while (decide == 'Y' || decide == 'y');
    }

    void Menu() override
    {
        int h = -1;
        do
        {
            cout << "Press 1. to add a cat\n";
            cout << "Press 2 to view requests\n";
            cout << "Press 3 to view cats\n";
            cout << "Press 4 to update request status\n";
            cout << "Press 0 to exit\n";
            cin >> h;
            cin.ignore();
            if (h == 1)
            {
                addCats();
            }
            else if (h == 2)
            {
                cout << "Manage requests\n";
                viewRequests();
            }
            else if (h == 3)
            {
                cout << "All Cats\n";
                vewCats();
            }
            else if (h == 4)
            {
                cout << "Update requests\n";
                Request request("", "", "", 0); // Creating a Request object
                request.updateStatus();
            }
            else if (h == 0)
            {
                cout << "Exiting\n";
                return;
            }
            else
            {
                cout << "Invalid choice\n";
            }
        } while (h != 0);
    }

    void viewCats()
    {
        User::vewCats();
    }

    void viewRequests()
    {
        Request request("", "", "", this);
        request.getrequests();
    }
};

int main() {

    int choice=1;
    int menu;
    Admin newadmin;
    User newUser;
    do
    {
        cout << "Cat adoption system\n";
        cout << "Choose one of the following\n";
        cout << "Press 1 to continue as an Administrator\n";
        cout << "Press 2 to continue as a User\n";
        cout << "Press 0 to exit\n";
        cin >> menu;
        switch (menu)
        {
        case 1: {

            cout << "Press 1 to Register an account\n";
            cout << "Press 2 to login into existing account\n";
            cout << "Press 0 to exit\n";
            int adminchoice;
            cin >> adminchoice;
            cin.ignore();
            //Admin newadmin;
            string _adminId, _full_name, _name, _email, _pass, _address;
            switch (adminchoice)
            {
            case 1: {
                cout << "Enter admin id\n";
                getline(cin, _adminId);
                cout << "Enter your name\n";
                getline(cin, _full_name);
                cout << "Enter username\n";
                getline(cin, _name);
                cout << "Enter your email\n";
                getline(cin, _email);
                cout << "Enter your password\n";
                getline(cin, _pass);
                cout << "Enter your address\n";
                getline(cin, _address);
                Admin newadmin(_adminId, _full_name, _name, _email, _pass, _address);
                newadmin.Register();
                newadmin.Login();
                break;
            }
            case 2: newadmin.Login();
                break;
            case 0: cout << "Exiting\n";
                break;
            default: cout << "Enter a valid option\n";
            }
            break;
        }
        case 2: {
            int userchoice;
            cout << "Press 1 to create an account\n";
            cout << "Press 2 to log in to an existing account\n";
            cout << "Press 3 to exit\n";
            cin >> userchoice;
            cin.ignore();
            string  _full_name, _name, _email, _pass, _address;
            switch (userchoice)
            {


            case 1:
            {
                cout << "Enter your name\n";
                getline(cin, _full_name);
                cout << "Enter username\n";
                getline(cin, _name);
                cout << "Enter your email\n";
                getline(cin, _email);
                cout << "Enter your password\n";
                getline(cin, _pass);
                cout << "Enter your address\n";
                getline(cin, _address);
                User newUser(_full_name, _name, _email, _pass, _address);
                newUser.Register();
                newUser.Login();
                break;
            }
            case 2: newUser.Login();
                break;
            case 3: break;
            default:cout << "Choose a valid option\n";
            }
            break;
        }
        case 3:break;
        default: cout << "Enter a valid choice\n";
        }

    } while (choice < 0 || choice > 3);
    return 0;
}
