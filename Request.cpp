#include"request.h"
#include "User.h"
#include "Cat.h"
#include<fstream>
#include<string>
#include<sstream>
#include<iostream>
using namespace std;
Request::Request(string _catid, string catname, string question, User* _user) : cat_id(_catid), cat_name(catname), result(question), user(_user)
{
    //			cat_id=_catid;
    //			cat_name=catname;
    status = "pending";
    //			User=_user;
}
void Request::makerequest() //storing requests
{
    ofstream requestfile("requests.txt", ios::app);
    requestfile << cat_id << ',' << cat_name << ',' << user->get_username() << ',' << status << ',' << result << endl;
    requestfile.close();
    //cout<<user->get_username();
    cout << "Your adoption request has been received and is pending. We'll let you know about the status of your request shortly\n";
}
void Request::updateStatus() {
    char choice;
    do {
        ifstream updatestatus("requests.txt");
        ofstream tempfile("temp.txt", ios::app);
        string id, name_cat, _status, user;
        bool updated = false;

        cout << "Would you like to update the status. Y/N\n";
        cin >> choice;
        cin.ignore();
        if (choice == 'Y' || choice == 'y') {
            cout << "Enter the catID to update the status\n";
            getline(cin, id);
            cout << "Enter the name of the cat\n";
            getline(cin, cat_name);
            cout << "Enter name of user who's request status you want to change\n";
            getline(cin, user);
            cout << "Enter status such as pending, rejected, or approved\n";
            getline(cin, status);

            string catid, username, catName, Status, questionnaire_result;
            string line;

            if (!updatestatus) {
                cout << "Error opening file\n";
            }
            if (!tempfile) {
                cout << "Error opening file\n";
            }

            while (getline(updatestatus, line)) {
                stringstream ss(line);
                getline(ss, catid, ',');
                getline(ss, catName, ',');
                getline(ss, username, ',');
                getline(ss, Status, ',');
                getline(ss, questionnaire_result);

                if (catid == id && username == user && catName == cat_name) {
                    tempfile << catid << ',' << catName << ',' << username << ',' << status << ',' << questionnaire_result << endl;
                    updated = true;
                }
                else if (catid == id && catName == cat_name) {
                    tempfile << catid << ',' << catName << ',' << username << ',' << "rejected" << ',' << questionnaire_result << endl;
                }
                else {
                    tempfile << line << endl;
                }
            }

            updatestatus.close();
            tempfile.close();

            if (updated) {
                remove("requests.txt");
                rename("temp.txt", "requests.txt");
                cout << "Request updated successfully\n";
                updateCatAvailability(id, status == "approved" ? false : true);
            }
            else {
                remove("temp.txt");
                cout << "No requests found with this id or name\n";
            }
        }
        else {
            cout << "No changes made\n";
        }

    } while (choice != 'N' && choice != 'n');
}
void Request::updateCatAvailability(const string& catId, bool availability)
{
    ifstream inFile("cats.txt");
    ofstream tempFile("temp_cats.txt");
    string line;

    if (!inFile || !tempFile) {
        cerr << "Error opening file\n";
        return;
    }

    while (getline(inFile, line)) {
        stringstream ss(line);
        string id, name, gender, age, breed, desc, status;
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, gender, ',');
        getline(ss, age, ',');
        getline(ss, breed, ',');
        getline(ss, desc, ',');
        getline(ss, status);

        if (id == catId) {
            status = availability ? "1" : "0"; // 1 for available, 0 for adopted
        }

        tempFile << id << ',' << name << ',' << gender << ',' << age << ',' << breed << ',' << desc << ',' << status << '\n';
    }

    inFile.close();
    tempFile.close();

    remove("cats.txt");
    rename("temp_cats.txt", "cats.txt");
}

//void Request::updateStatus()
//		{
//			 char choice;
//    		do
//    		{
//			ifstream updatestatus("requests.txt");
//			ofstream tempfile("temp.txt",ios::app);
//			//char choice;
//			string id;
//			string name_cat,_status,user;
//			bool updated=false;
//			cout<<"Would you like to update the status. Y/N\n";
//			cin>>choice;
//			cin.ignore();
//			if(choice=='Y'||choice=='y')
//			{
//				cout<<"Enter the catID to update the status\n";
//				getline(cin,id);
//				//cin.ignore();
//				cout<<"Enter the name of the cat\n";
//				getline(cin,cat_name);
//				cout<<"Enter name of user who's request status you want to change\n";
//				getline(cin,user);
//				cout<<"Enter status such as pending,rejected or approved\n";
//				getline(cin,status);
//				string catid,username,catName,Status,questionnaire_result;
//				string line;
//				if(!updatestatus)
//				{
//					cout<<"Error opening file\n";
//				}
//				if(!tempfile)
//				{
//					cout<<"Error opening file\n";
//				}
//				while(getline(updatestatus,line))
//				{
//					stringstream ss(line);
//					getline(ss,catid,',');
//					getline(ss,catName,',');
//					getline(ss,username,',');
//					getline(ss,Status,',');
//					getline(ss,questionnaire_result);
//					//checking if the entered id matches the one in the file
//				if (catid == id && username == user && catName==cat_name)
//                {
//                    tempfile << catid << ',' << catName << ',' << username << ',' << status <<','<<questionnaire_result<< endl;
//                    updated = true;
//                }
//                // Reject all other requests for the same cat
//                else if (catid == id && catName==cat_name)
//                {
//                    tempfile << catid << ',' << catName << ',' << username << ',' << "rejected" << ','<<questionnaire_result <<endl;
//                }
//					else
//					{
//						tempfile<<line<<endl;
//					}
//				}
//				updatestatus.close();
//				tempfile.close();
//				if(updated)
//				{
//					remove("requests.txt");
//					rename("temp.txt","requests.txt");
//					cout<<"Request updated successfully\n";
//				}
//				else
//				{
//					//delete tempfile if no changes are made
//					remove("temp.txt");
//					cout<<"No requests found with this id or name\n";
//				}
//				
//			}
//			else
//			{
//				cout<<"No changes made"<<endl;
//			}
//			
//		}while (choice != 'N' && choice != 'n');
//	}
void Request::getrequests()
{
    ifstream readRequests("requests.txt");
    string catid, username, catName, Status, questionnaire_result;
    string line;
    if (!readRequests)
    {
        cerr << "Error opening file\n";
    }
    while (getline(readRequests, line))
    {
        stringstream ss(line);
        getline(ss, catid, ',');
        getline(ss, catName, ',');
        getline(ss, username, ',');
        getline(ss, Status, ',');
        getline(ss, questionnaire_result);

        cout << "Request for " << catid << " named " << catName << " from " << username << " and the adoption requests status is " << Status;
        cout << " Questionnaire result: " << questionnaire_result << endl;

    }
    readRequests.close();

}


