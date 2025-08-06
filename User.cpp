#include "User.h"
#include "Request.h"
#include<iostream>
#include<string>
#include<sstream>
#include<fstream>
using namespace std;

User::User() : name(""), email(""), username(""), address(""), password("") {}
User::User(string _full_name, string _name, string _email, string _pass, string _address) {
    name = _full_name;
    username = _name;
    email = _email;
    password = _pass;
    address = _address;
}

void User::Register() {
    ofstream registration("register_user.txt", ios::app);
    registration << name << ',' << username << ',' << email << ',' << password << ',' << address << '\n';
    cout << "Your account registered successfully\n";
    registration.close();
}
void User::setUserDetails(const string& _full_name, const string& _username, const string& _email, const string& _pass, const string& _address) {
    name = _full_name;
    username = _username;
    email = _email;
    password = _pass;
    address = _address;
}

void User::Login() {
    string Username, Pass;
    cout << "User Login\n";
    cout << "Enter username\n";
    getline(cin, Username);
    cout << "Enter password\n";
    getline(cin, Pass);
    ifstream Login("register_user.txt", ios::app);
    string filename, fileUsername, fileemail, filepassword, fileAddress;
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
            getline(ss, filename, ',');
            getline(ss, fileUsername, ',');  // Read username
            getline(ss, fileemail, ',');     // Read email
            getline(ss, filepassword, ',');  // Read password
            getline(ss, fileAddress, ',');
            if (fileUsername == Username && filepassword == Pass)
            {
                found = true;
                setUserDetails(filename, fileUsername, fileemail, filepassword, fileAddress);
                cout << "Login Successful. Welcome: " << get_username() << endl;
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

void User::Menu()
{
    int h = -1;
    do {
        cout << "Press 1. to View Cats\n";
        cout << "Press 2 to request an adoption \n";
        cout << "Press 3 to filter cat results\n";
        cout << "Press 4 See request status\n";
        cout << "Press 0 to exit\n";
        cin >> h;
        cin.ignore();
        if (h == 1)
        {
            vewCats();
        }
        else if (h == 2)
        {
            cout << "\t\t\tAdoption Request\n";
            makeAdoptionRequest(this);
        }
        else if (h == 3)
        {
            cout << "Cats\n";
            filterCats();
        }
        else if (h == 4)
        {
            notifyRequestStatus();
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
void User::vewCats()
{
    ifstream viewCats("cats.txt");
    if (!viewCats)
    {
        cerr << "Error opening file\n";
    }
    string lines;
    while (getline(viewCats, lines))
    {
        stringstream ss(lines);
        string catid, cat_name, cat_gender, cat_breed, cat_desc, age_str;
        bool availabilitystatus;
        getline(ss, catid, ',');
        getline(ss, cat_name, ',');
        getline(ss, cat_gender, ',');
        getline(ss, age_str, ',');
        getline(ss, cat_breed, ',');
        getline(ss, cat_desc, ',');
        ss >> availabilitystatus;
        cout << "Cat Id: " << catid << endl;
        cout << "Cat name: " << cat_name << endl;
        cout << "Cat gender: " << cat_gender << endl;
        cout << "Cat age: " << age_str << endl;
        cout << "Cat breed: " << cat_breed << endl;
        cout << "Description: " << cat_desc << endl;
        cout << "Availability status: " << (availabilitystatus ? "available" : "adopted") << endl;
    }
    viewCats.close();
}
void User::filterCats(int filter_choice) {
    ifstream viewcats("cats.txt");
    if (!viewcats) {
        cout << "Error opening file\n";
    }
    else {
        string lines;
        bool found = false;

        if (filter_choice == 1) {
            string breed;
            cout << "Enter breed please!\n";
            getline(cin, breed);

            while (getline(viewcats, lines)) {
                stringstream ss(lines);
                string catid, cat_name, cat_gender, cat_breed, cat_desc, age_str;
                bool available;
                getline(ss, catid, ',');
                getline(ss, cat_name, ',');
                getline(ss, cat_gender, ',');
                getline(ss, age_str, ',');
                getline(ss, cat_breed, ',');
                getline(ss, cat_desc, ',');
                ss >> available;
                if (cat_breed == breed) {
                    found = true;
                    cout << "Cat Id: " << catid << endl;
                    cout << "Cat Name: " << cat_name << endl;
                    cout << "Cat Gender: " << cat_gender << endl;
                    cout << "Cat's Age: " << age_str << endl;
                    cout << "Cat Breed: " << cat_breed << endl;
                    cout << "Cat Description: " << cat_desc << endl;
                    cout << "Availability: " << (available ? "available" : "adopted") << endl;
                    cout << endl;
                }
            }
            if (!found) {
                cout << "No results found for your query\n";
            }
        }
        else if (filter_choice == 2) {
            string Age;
            cout << "Enter age please!\n";
            getline(cin, Age);

            while (getline(viewcats, lines)) {
                stringstream ss(lines);
                string catid, cat_name, cat_gender, cat_breed, cat_desc, age_str;
                bool available;
                getline(ss, catid, ',');
                getline(ss, cat_name, ',');
                getline(ss, cat_gender, ',');
                getline(ss, age_str, ',');
                getline(ss, cat_breed, ',');
                getline(ss, cat_desc, ',');
                ss >> available;

                if (age_str == Age) {
                    found = true;
                    cout << "Cat Id: " << catid << endl;
                    cout << "Cat Name: " << cat_name << endl;
                    cout << "Cat Gender: " << cat_gender << endl;
                    cout << "Cat's Age: " << age_str << endl;
                    cout << "Cat Breed: " << cat_breed << endl;
                    cout << "Cat Description: " << cat_desc << endl;
                    cout << "Availability: " << (available ? "available" : "adopted") << endl;
                    cout << endl;
                }
            }
            if (!found) {
                cout << "No matching results for your query\n";
            }
        }
    }
    viewcats.close();
}

void User::filterCats() {
    int filter_choice;
    do {
        cout << "Would you like to filter by breed or age\nPress 1 for breed and 2 for age\n";
        cin >> filter_choice;
        cin.ignore();

        if (filter_choice != 1 && filter_choice != 2) {
            cout << "Invalid choice. Please enter 1 for breed or 2 for age.\n";
        }
    } while (filter_choice != 1 && filter_choice != 2);

    filterCats(filter_choice);
}

void User::notifyRequestStatus() {
    ifstream requestsFile("requests.txt");
    if (!requestsFile) {
        cout << "Error opening requests file\n";
        return;
    }

    string line;
    while (getline(requestsFile, line)) {
        stringstream ss(line);
        string requestCatId, requestCatName, requestUsername, status, result;
        getline(ss, requestCatId, ',');
        getline(ss, requestCatName, ',');
        getline(ss, requestUsername, ',');
        getline(ss, status, ',');
        getline(ss, result);

        if (requestUsername == this->get_username()) {

            cout << "Your request for cat " << requestCatName << " (ID: " << requestCatId << ") is: " << status << endl;
        }
    }


    requestsFile.close();
}
string User::questionnaire()
{
    cout << "Please fill out this questionnaire before making a request\n";
    const int max_ques = 5;
    string result;
    int request[max_ques];
    string questions[max_ques]
    {
        "1. Do you have prior experience of owning a cat?\n",
        "2. Do you have enough time to spend with the cat on daily basis?\n",
        "3. Are you financially capable of taking care of the cat (for e.g food, veterinary care, etc)?\n",
        "4. Do you have a suitable living condition for the cat?\n",
        "5. Are you prepared to handle any behavioral issues the cat may have?"

    };
    cout << "Please answer the following questions on the scale from 1 to 5\n";
    cout << "1 (strongly disagree)\n2 (disagree)\n3(neutral)\n4(agree)\n5(strongly agree)\n";
    for (int i = 0;i < max_ques;i++)
    {
        do {
            cout << questions[i] << "\nAnswer: ";
            cin >> request[i];
            if (request[i] < 1 || request[i]>5)
            {
                cout << "Invalid response. Enter again please\n";
            }
        } while (request[i] < 1 || request[i]>5);
    }
    cout << "Thanks for responding. Now you can make an adoption request. Here are your responses\n ";
    int low = 0;
    int med = 0;
    int high = 0;
    for (int i = 0;i < max_ques;i++)
    {
        cout << questions[i] << " " << request[i] << endl;
        if (request[i] < 3)
        {
            low++;
        }
        else if (request[i] >= 3 && request[i] < 4)
        {
            med++;
        }
        else if (request[i] == 4 || request[i] >= 5)
        {
            high++;
        }
    }

    if (low >= 2) {
        result = "Weak";

    }
    else if (med >= 2) {
        result = "Average";
    }
    else if (high >= 3) {
        result = "Good";
    }
    else if (high == 5)
    {
        result = "Excellent";
    }
    else {
        result = "Unclear";
    }


    return result;
}
void User::makeAdoptionRequest(User* currentUser) {
    questionnaire_result = questionnaire();
    cin.ignore();
    bool catFound = false;
    string catId, catName;
    cout << "Enter the Cat ID you want to adopt: ";
    getline(cin, catId);
    cout << "Enter the name of the cat you want to adopt\n";
    getline(cin, catName);
    //used file handling to find out if the cat really exists or not!!!
    ifstream viewCats("cats.txt");
    if (!viewCats) {
        cerr << "Error opening file\n";
        return;
    }


    string line;
    while (getline(viewCats, line)) {
        stringstream ss(line);
        string id, name, gender, age, breed, desc, status;
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, gender, ',');
        getline(ss, age, ',');
        getline(ss, breed, ',');
        getline(ss, desc, ',');
        getline(ss, status);

        if (id == catId && name == catName && status == "1") {
            catFound = true;
            break;
        }
    }
    viewCats.close();

    if (!catFound) {
        cout << "Cat not found. or either it is adopted\n";
        return;
    }

    Request request(catId, catName, questionnaire_result, this);
    request.makerequest();
}

string User::get_full_name()
{
    return name;
}
string User::get_username()
{
    return username;
}
string User::get_email()
{
    return email;
}
string User::get_address()
{
    return address;
}
string User::get_password()
{
    return password;
}
string User::get_result()
{
    return questionnaire_result;
}