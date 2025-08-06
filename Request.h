#pragma once
#include<string>
using namespace std;
class User;
class Request
{
	int req_id;
	string status;
	string cat_id;
	string cat_name;
	User* user;
	string result;
public:
	Request(string _catid, string catname, string _result, User* _user);
	void makerequest(); //storing requests

	//viewing all the requests for admin
	void getrequests();
	void updateStatus();
	bool checkExistingRequest();
	void updateCatAvailability(const string& catId, bool availability);

};



