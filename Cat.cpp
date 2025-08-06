#include "Request.h"
#include "Cat.h"
#include<iostream>
#include<string>
#include<sstream>
#include<fstream>
using namespace std;
Cat::Cat() {}
Cat::Cat(string _catid, string _name, string _gender, int _age, string _breed, string _desc, bool _status)
{
    catId = _catid;
    catname = _name;
    gender = _gender;
    age = _age;
    breed = _breed;
    description = _desc;
    available_status = _status;
}

void Cat::displayCats() const
{
    cout << "Cat Id: " << catId << endl;
    cout << "Cat Name: " << catname << endl;
    cout << "Cat's Gender: " << gender << endl;
    cout << "Cat's breed: " << breed << endl;
    cout << "Description: " << description << endl;
    cout << "Age: " << age << endl;
    cout << "Status: " << (available_status ? "available" : "adopted") << endl;
}
void Cat::writeCats()
{
    ofstream cats("cats.txt", ios::app);
    if (cats.is_open())
    {
        cats << catId << ',' << catname << ',' << gender << ',' << age << ',' << breed << ',' << description << ',' << get_status() << endl;
    }
    else
    {
        cout << "Error opening file\n";
    }
    cats.close();
}


string Cat::get_catid()
{
    return catId;
}
string Cat::get_catname()
{
    return catname;
}
string Cat::get_catbreed()
{
    return breed;
}
string Cat::get_desc()
{
    return description;
}
bool Cat::get_status()
{
    return available_status;
}