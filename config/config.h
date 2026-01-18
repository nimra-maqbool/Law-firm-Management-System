//
// Created by Waleed Hussain on 5/14/2022.
//

#ifndef LAW_FIRM_CASE_MANAGEMENT_SYSTEM_CONFIG_H
#define LAW_FIRM_CASE_MANAGEMENT_SYSTEM_CONFIG_H

#include "mysql/mysql.h"
#include "../include-headers/include-std.h"
#include "../database/DbCredentials.h"


class Config {
    MYSQL *connection;
    string checkConfigFileLocation, databaseCredentialsFileLocation;
    fstream checkConfigFile, databaseCredentialsFile;


public:
    Config() {
        checkConfigFileLocation = "../f-config.txt";
        connection = mysql_init(nullptr);
        databaseCredentialsFileLocation = "../database/credentials.txt";
    }

    void setupForFirstTime();

    void loadDatabaseCredentials(DbCredentials &credentials);

    bool configured();


};

struct lawFirmInfo {
    string firmName = " ";
    string address = " ";
    string contactEmail = " ";
    string generalEmail = " ";
    long int fax = 0;
    long int contactNumber = 0;
    long int countryCallingCode = 0;
};


#endif //LAW_FIRM_CASE_MANAGEMENT_SYSTEM_CONFIG_H
