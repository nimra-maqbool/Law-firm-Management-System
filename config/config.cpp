//
// Created by Waleed Hussain on 5/14/2022.
//

#include "config.h"
#include "../include-headers/include-std.h"
#include "mysql/mysql.h"

#include "../database/DatabaseHandler.h"

bool Config::configured() {
    checkConfigFile.open(checkConfigFileLocation, ios::in);
    if (checkConfigFile.is_open()) {
        checkConfigFile.close();
        return true;
    } else {
        return false;
    }
}

void Config::setupForFirstTime() {
    DbCredentials credentials;
    cout << "####  Configuring software for the first time ####\n"
            "enter the information ahead carefully!\n";
    bool connectionEstablished = false;
    while (!connectionEstablished) {
        cout << "Database hostname: ";
        getline(cin, credentials.hostname);
        cout << "Database username: ";
        getline(cin, credentials.username);
        cout << "Database password: ";
        getline(cin, credentials.password);
        cout << "Database to use: ";
        getline(cin, credentials.database);
        cout << "Port to use (enter 0 to use default): ";
        cin >> credentials.port;
//        cout << credentials.hostname.c_str() << credentials.username.c_str() << credentials.password.c_str()
//             << credentials.database.c_str() << credentials.port << endl;    // <<-- test line to check inputs
        if (!mysql_real_connect(connection, credentials.hostname.c_str(), credentials.username.c_str(),
                                credentials.password.c_str(),
                                credentials.database.c_str(), credentials.port, nullptr, 0)) {
            connectionEstablished = false;

            cout << "!!! INVALID CREDENTIALS. Connection Error:\n" << mysql_error(connection)
                 << "\nPlease re-enter... \n";
            cin.ignore();
        } else {
            connectionEstablished = true;
            cout << "Credentials verified. Connection established successfully\n";
            databaseCredentialsFile.open(databaseCredentialsFileLocation, ios::out);
            if (!databaseCredentialsFile.is_open()){
                cout << "File error" << endl;
            }
            databaseCredentialsFile << credentials.hostname << "\n" << credentials.username << "\n"
                                    << credentials.password
                                    << "\n" << credentials.database << "\n" << credentials.port;
            databaseCredentialsFile.close();
        }
    }
    cout << "Creating admin user.\n"
            "Enter username: ";
    cin.ignore();
    string username, password, email;
    getline(cin, username);
    cout << "Password: ";
    getline(cin, password);
    cout << "Email: ";
    getline(cin,email);

    stringstream queryString;
    queryString << "INSERT INTO users(name,password,email,role) VALUES ('" << username << "','" << password <<"','" << email << "','admin')";
    //cout << queryString.str() << endl; // <---- check line to check query creation
    string executionQuery = queryString.str();
    int state = mysql_query(connection,executionQuery.c_str());
    if (state == 0){
        cout << "Admin user created successfully. You can now login with your new credentials and start customizing\n";
    } else {
        cout << "error\n " << mysql_error(connection) << endl;
    }
    checkConfigFile.open(checkConfigFileLocation,ios::out);
    checkConfigFile << " ";
    checkConfigFile.close();

    mysql_close(connection);

}

void Config::loadDatabaseCredentials(DbCredentials &credentials) {
    databaseCredentialsFile.open(databaseCredentialsFileLocation, ios::in);
    if (databaseCredentialsFile.is_open()){
        databaseCredentialsFile >> credentials.hostname;
        databaseCredentialsFile >> credentials.username;
        databaseCredentialsFile >> credentials.password;
        databaseCredentialsFile >> credentials.database;
        databaseCredentialsFile >> credentials.port;
        databaseCredentialsFile.close();
    } else {
        cout << "error. file does not exist\n";
    }


}



