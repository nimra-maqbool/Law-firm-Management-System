//
// Created by Waleed Hussain on 5/18/2022.
//

#include "loginSystem.h"
#include "../user-management/user-menus/menus.h"

LoginSystem::LoginSystem(DatabaseHandler *db) {
    handler = db;
    name = " ";
    email = " ";
    role = " ";
}

void LoginSystem::loginLoop() {
    string opt;
    do {
        cout << "1. Login\n"
                "2. Reset password\n"
                "3. Exit \n"
                "Your selection: ";
        getline(cin, opt);
        system("clear");
        if (opt == "1") {
            this->loginAction();
        } else if (opt == "2") {
            this->resetPassword();
        } else if (opt == "3") {
            cout << "Exited successfully\n";
            this->resetLoginSystem();
            system("pause");
        }

    } while (opt != "3");
}

void LoginSystem::loginAction() {
    string enteredPassword, enteredEmail;
    cout << "Enter email: ";
    getline(cin, enteredEmail);
    cout << "Enter Password: ";
    getline(cin, enteredPassword);
    if (handler->checkUserNameAndPassword(enteredEmail, enteredPassword)) {
        //upon successfully logging in
        email = enteredEmail;
        handler->getUserNameAndRole(name, role, email);
        system("clear");
        cout << "######### Welcome " << name << "##########" << endl;
        if (role != "lawyer" && role != "manager") {
            Menu menu(handler, role);
            menu.menuSelector(); // calling function to display all the respective firmWideCaseMenu for the role
        } else {
            Menu menu(handler, role, email, name);
            menu.menuSelector(); // calling function to display all the respective firmWideCaseMenu for the role
        }


    } else {
        cout << "Email or password entered is invalid\n";
    }
}

void LoginSystem::resetPassword() {
    string enteredPassword, enteredEmail;
    cout << "Enter email: ";
    getline(cin, enteredEmail);
    cout << "Enter Password: ";
    getline(cin, enteredPassword);
    if (handler->checkUserNameAndPassword(enteredEmail, enteredPassword)) {
        //upon successfully user

    } else {
        cout << "Email entered is invalid\n";
    }
}

bool LoginSystem::checkUserPresent(const string &enteredEmail) {
    bool present = false;
    MYSQL_RES *res = nullptr;
    MYSQL_ROW row = nullptr;
    stringstream ss;
    ss << "SELECT email FROM users" << endl;
    handler->executeQuery(ss.str(), res);
    while ((row = mysql_fetch_row(res))) {
        if (enteredEmail == row[0]) {
            present = true;
        }
    }

    return present;
}

bool LoginSystem::matchPassword(const string &enteredEmail, const string &enteredPassword) {
    bool matchFound = false;
    MYSQL_RES *res = nullptr;
    MYSQL_ROW row;
    stringstream ss;
    ss << "SELECT email,password FROM users" << endl;
    res = handler->executeQuery(ss.str());
    while ((row = mysql_fetch_row(res))) {
        if (enteredEmail == row[0] && enteredPassword == row[1]) {
            matchFound = true;
            email = enteredEmail;
        }
    }

    return matchFound;

}

void LoginSystem::getNameAndRoleFromDb() {
    MYSQL_RES *res = nullptr;
    MYSQL_ROW row;
    stringstream ss;
    ss << "SELECT name,email,role FROM users" << endl;
    res = handler->executeQuery(ss.str());
    while ((row = mysql_fetch_row(res))) {
        if (email == row[1]) {
            name = row[0];
            role = row[2];
        }
    }
}
