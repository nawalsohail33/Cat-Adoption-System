#pragma once
#include<string>
using namespace std;
class Cat
{
    string catId;
    string catname;
    string gender;
    int age;
    string breed;
    string description;
    bool available_status;
public:
    Cat();
    Cat(string _catid, string _name, string _gender, int _age, string _breed, string _desc, bool _status);
    void displayCats() const;
    void writeCats();
    string get_catid();
    string get_catname();
    string get_catbreed();
    string get_desc();
    bool get_status();
};

