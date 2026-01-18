#include <iostream>

using namespace std;

#include "config/config.h"
#include "database/DatabaseHandler.h"
#include "database/DbCredentials.h"
#include "login-system/loginSystem.h"
#include <ctime>
#include "include-headers/Date.h"
//#include "Poco/Net/SMTPClientSession.h"
//#include "Poco/Net/MailMessage.h"
#include "email-system/EmailFunctions.h"

static bool configCheckPassed = false;
DatabaseHandler *DatabaseHandler::instance = nullptr; // initializing instance for db
int main() {
//    Poco::Net::MailMessage msg;
    // checking project configuration
    Config config;
    if (config.configured()) {
        configCheckPassed = true;
        cout << "Project configured\n";
    } else {
        cout << "First time configuration required\n";
        config.setupForFirstTime();
    }

    // establishing database connection
    DbCredentials credentials;
    config.loadDatabaseCredentials(credentials);
    DatabaseHandler *database = database->createInstance();
    database->setCredentials(credentials);
    if (database->makeConnection()) {
        // system("clear");
    }

    // loging in user
    lawFirmInfo info;
    database->getLawFirmInfo(info);
    // test code
//    EmailFunctions mail;
//    mail.loadCredentials(database);
//    string email = "hussain.waleed1@gmail.com", subject = "ALLAH KA SHUKAR",
//            content = "Finally able to send mail from c++";
//    string name = "waleed";
//    mail.sendEmail(email, name, subject, content);

    time_t curr_time;
    Date d;

    curr_time = time(nullptr);
    char *tm = ctime(&curr_time);
    cout << "Today is : " << tm;
    cout << "_-_-_-_-_-_-_-_-_  " << info.firmName << "  _-_-_-_-_-_-_-_-_\n";
    LoginSystem loginSystem(database);
    loginSystem.loginLoop();

    database->closeConnection();
    return 0;
}
