Cat Patrol – Cat Adoption Management System
Project Overview
Cat Patrol is an Object-Oriented Programming (OOP) based C++ console application designed to simulate a Cat Adoption System. The system allows users to adopt cats, and admins to manage available cats and adoption requests. It includes features like user registration/login, cat management, request tracking, and status updates, following key principles of object-oriented design such as encapsulation, inheritance, and composition.

This project was developed as a term project for the Object-Oriented Programming course.

Technologies Used
C++ (Object-Oriented Programming)

File Handling (Text files for data persistence)

Console-based UI

Roles in the System
1. Admin
Add new cats (up to 15).

View all adoption requests.

Approve or reject user requests.

Update cat availability status accordingly.

2. User
Register and log in.

View list of available cats.

Fill a one-time adoption questionnaire.

Make adoption requests for specific cats.

Can reattempt adoption if cat is already taken.

Class Breakdown
User Class
Attributes: full_name, username, email, password, address, questionnaireFilled

Functionalities:

Register/Login

View cats

Make adoption request

Fill questionnaire (once)

Admin Class
Attributes: adminId, full_name, username, email, password, address

Functionalities:

Add cats (with attributes like name, age, breed, etc.)

View all requests

Update request status (approve/reject)

Cat Class
Attributes: catId, name, age, gender, breed, description, available

Functionalities:

Add cat

Display cat

Update availability

Request Class
Attributes: requestId, catId, catName, username, status, result

Functionalities:

Make a request

Check for existing request

View all requests

Update request status

Update cat availability upon approval/rejection

File Handling
The system uses text files to persist data for users, cats, and requests.

Every record is stored line by line and parsed as needed.

Requests and users are cross-linked via username and catId.

How to Run
Open the project in an IDE like Code::Blocks or Visual Studio.

Make sure all .cpp and .h files are in the same project folder.

Compile and run main.cpp.

Follow on-screen options to register, login, and manage adoption processes.

Key Features
One-time questionnaire enforcement before adoption.

Re-attempt adoption flow if cat is already adopted.

Admin controls over approval/rejection.

Simple file-based data storage system.

Object-Oriented approach with modular class structure.

Future Improvements
Add GUI using Qt or wxWidgets.

Migrate to a database like SQLite.

Add password hashing for security.

Implement notification system on approval/rejection.
