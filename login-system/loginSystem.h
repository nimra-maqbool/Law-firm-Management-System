//
// Created by Waleed Hussain on 5/18/2022.
//

#ifndef LAW_FIRM_CASE_MANAGEMENT_SYSTEM_LOGINSYSTEM_H
#define LAW_FIRM_CASE_MANAGEMENT_SYSTEM_LOGINSYSTEM_H

#include "../include-headers/include-std.h"
#include "mysql/mysql.h"
#include "../database/DatabaseHandler.h"

class LoginSystem {
    DatabaseHandler *handler;
    string role;
    string name;
    string email;
public:
    explicit LoginSystem(DatabaseHandler *db);

    friend DatabaseHandler;

    void loginLoop();

    void loginAction();

    void resetPassword();

    bool checkUserPresent(const string &enteredEmail);

    bool matchPassword(const string &enteredEmail, const string &enteredPassword);

    void getNameAndRoleFromDb();

    string getRole() { return role; }

    string getName() { return name; }

    string getEmail() { return email; }

    void resetLoginSystem() {
        role = " ";
        name = " ";
        email = " ";
    }
};


#endif //LAW_FIRM_CASE_MANAGEMENT_SYSTEM_LOGINSYSTEM_H
