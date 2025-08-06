#pragma once
#include<string>
using namespace std;
class User
{

    string name;
    string email;
    string username;
    string address;
    string password;
    string questionnaire_result;
public:
    User();
    User(string _full_name, string _name, string _email, string _pass, string _address);

    virtual void Register();
    virtual void Login();
    void makeAdoptionRequest(User* currentUser);
    virtual void Menu();
    void vewCats();
    void filterCats();
    void filterCats(int filter_choice);
    void notifyRequestStatus();
    void setUserDetails(const string& _full_name, const string& _username, const string& _email, const string& _pass, const string& _address);
    string questionnaire();
    string get_full_name();
    string get_username();
    string get_email();
    string get_address();
    string get_password();
    string get_result();
};



