//
// Created by Waleed Hussain on 5/15/2022.
//

#ifndef LAW_FIRM_CASE_MANAGEMENT_SYSTEM_DBCREDENTIALS_H
#define LAW_FIRM_CASE_MANAGEMENT_SYSTEM_DBCREDENTIALS_H

#include "../include-headers/include-std.h"

class DbCredentials {
public:
    string hostname;
    string username;
    string password;
    string database;
    int port;
    friend MYSQL;

    DbCredentials() {
        hostname = " ";
        username = " ";
        password = " ";
        database = " ";
        port = 0;
    }

    DbCredentials(const DbCredentials &db) {
        hostname = db.hostname;
        username = db.username;
        password = db.password;
        database = db.database;
        port = db.port;
    }

    void display() const {
        cout << "hostname: " << hostname << endl;
        cout << "username: " << username << endl;
        cout << "password: " << password << endl;
        cout << "database: " << database << endl;
        cout << "port: " << port << endl;
    }
};


#endif //LAW_FIRM_CASE_MANAGEMENT_SYSTEM_DBCREDENTIALS_H
