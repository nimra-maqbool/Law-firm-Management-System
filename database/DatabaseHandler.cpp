//
// Created by Waleed Hussain on 5/15/2022.
//

#include "DatabaseHandler.h"
#include "mysql/mysql.h"

bool checkCredentials(DbCredentials &cr) { // to check if the credentials are right
    MYSQL *connection = mysql_init(nullptr);
    cout << "Database hostname: ";
    getline(cin, cr.hostname);
    cout << "Database username: ";
    getline(cin, cr.username);
    cout << "Database password: ";
    getline(cin, cr.password);
    cout << "Database to use: ";
    getline(cin, cr.database);
    cout << "Port to use (enter 0 to use default): ";
    cin.ignore();
    cin >> cr.port;
    if (!mysql_real_connect(connection, cr.hostname.c_str(), cr.username.c_str(),
                            cr.password.c_str(),
                            cr.database.c_str(), cr.port, nullptr, 0)) {
        return false;
    } else {
        return true;
        //mysql_close(connection); // closing connection
    }
}

// singleton type class constructor
DatabaseHandler::DatabaseHandler() {
    connection = mysql_init(nullptr);
    res = nullptr;
    row = nullptr;

}

DatabaseHandler *DatabaseHandler::createInstance() {
    if (!instance) {
        instance = new DatabaseHandler;
    }
    return instance;
}

bool DatabaseHandler::makeConnection() {
    bool reconnect = true;
    mysql_options(connection, MYSQL_OPT_RECONNECT, &reconnect); // db option set to auto reconnect

    if (!mysql_real_connect(connection, credentials.hostname.c_str(), credentials.username.c_str(),
                            credentials.password.c_str(),
                            credentials.database.c_str(),
                            credentials.port,
                            nullptr,
                            0)) {
        cout << "Connection Error\n" << mysql_error(connection) << endl;
        return false;
    } else {
        cout << "Connection Established successfully\n";
        return true;
    }
}

void DatabaseHandler::setCredentials(DbCredentials &cr) {
    credentials.hostname = cr.hostname;

    credentials.username = cr.username;

    credentials.password = cr.password;

    credentials.database = cr.database;

    credentials.port = cr.port;
}

void DatabaseHandler::closeConnection() {
    mysql_close(connection);
}


//
//general purpose functions
void DatabaseHandler::reconnect() {
    mariadb_reconnect(connection); // if the connection has gone down

}

MYSQL_RES *DatabaseHandler::executeQuery(const string &query) {
    mariadb_reconnect(connection); // if the connection has gone down
    MYSQL_RES *rs = nullptr;
    if (!mysql_query(connection, query.c_str())) {
        cout << "Query error: " << mysql_error(connection) << endl;
    }
    rs = mysql_store_result(connection);


    return res;
}

void DatabaseHandler::executeQuery(const string &query, MYSQL_RES *r) {
    mariadb_reconnect(connection); // if the connection has gone down
    if (!mysql_query(connection, query.c_str())) {
        cout << "Query error: " << mysql_error(connection) << endl;
    }

    r = mysql_store_result(connection);
}

//
//user specific functions
bool DatabaseHandler::checkUserNameAndPassword(const string &email, const string &pwd) {
    res = nullptr;
    row = nullptr;
    bool found = false;
    mariadb_reconnect(connection); // if the connection has gone down
    int state = mysql_query(connection, "SELECT email,password FROM users");
    if (state == 0) {
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            if (row[0] == email && row[1] == pwd) {
                found = true;
            }
        }
    } else {
        cout << mysql_error(connection) << endl;
    }
    return found;
}

void DatabaseHandler::getUserNameAndRole(string &name, string &role, string &email) {

    res = nullptr;
    row = nullptr;

    int state = mysql_query(connection, "SELECT name,email,role FROM users");
    if (state == 0) {
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            if (row[1] == email) {
                name = row[0];
                role = row[2];
            }
        }
    } else {
        cout << mysql_error(connection) << endl;
    }

}

void DatabaseHandler::getLawFirmInfo(lawFirmInfo &info) {
    //mariadb_reconnect(connection); // if the connection has gone down
    int state = mysql_query(connection, "SELECT * FROM firmInfo");
    if (state == 0) {
        res = nullptr;
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            info.firmName = row[0];
            info.address = row[1];
            info.contactEmail = row[2];
            info.generalEmail = row[3];
            info.fax = stoi(row[4]);
            info.contactNumber = stoi(row[5]);
            info.countryCallingCode = stoi(row[6]);
        }
    }
}


void DatabaseHandler::editLawFirmInfo(lawFirmInfo &info) {
    string query;
    stringstream ss1;
    ss1 << "DELETE FROM firmInfo" << endl;
    query = ss1.str();
    int state = mysql_query(connection, query.c_str()); // deleting all data in the table
    if (state == 0) { // when successfully deleted
        stringstream ss; // to prepare string for new query
        ss // query here. (WRITE)
                << "INSERT INTO firmInfo (firmName, address, contactEmail, generalEmail, fax, contactNumber, countryCallingCode) VALUES ('"
                << info.firmName << "', '"
                << info.address << "', '"
                << info.contactEmail << "', '"
                << info.generalEmail << "', "
                << info.fax << ", "
                << info.contactNumber << ", "
                << info.countryCallingCode <<
                ")" << endl;
        query = ss.str();
        state = mysql_query(connection, query.c_str()); //
        if (state == 0) {
            cout << "Write to database successful\n";
        } else {
            cout << "Query unsuccessful\n";
            cout << mysql_error(connection) << endl;
            cin.get();
        }
    } else {
        cout << "Deletion of previous data un-successful\n";
        cout << mysql_error(connection) << endl;
        cin.get();
    }


}

void DatabaseHandler::deleteAllDataInTable(string tableName) {
    stringstream ss;
    ss << "DELETE FROM " << tableName << endl;
    string query = ss.str();
    mysql_query(connection, query.c_str());
}

bool DatabaseHandler::checkTableIsEmpty(const string &tableName) {
    delete[] res;
    res = nullptr;
    stringstream ss;
    bool isEmpty = false;
    ss << "SELECT * FROM " << tableName << endl;
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        int count = 0;
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            count++;
        }
        if (count == 0) {
            isEmpty = true;
        }
    } else {
        cout << "Query failed" << endl <<
             mysql_error(connection) << endl;

    }
    return isEmpty;
}


bool DatabaseHandler::checkUserExists(const string &email) {
    bool exists = false;
    res = nullptr;
    row = nullptr;
    //query here (READ)
    int state = mysql_query(connection, "SELECT email FROM users");
    if (state == 0) {
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            if (row[0] == email) {
                exists = true;
            }
        }
    } else {
        cout << mysql_error(connection) << endl;
    }
    return exists;
}

bool DatabaseHandler::checkUserWithRoleExists(const string &email, const string &role) {
    bool exists = false;
    res = nullptr;
    row = nullptr;
    //query here (READ)
    int state = mysql_query(connection, "SELECT email,role FROM users");
    if (state == 0) {
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            if (row[0] == email && row[1] == role) {
                exists = true;
            }
        }
    } else {
        cout << mysql_error(connection) << endl;
    }
    return exists;
}

void DatabaseHandler::updateUsersTable(const string &columnToUpdate, const string &newDataForTheColumn,
                                       const string &whereEmail) {

    stringstream ss;
    //query here (APPEND)
    ss << "UPDATE users SET " << columnToUpdate << " = '" << newDataForTheColumn << "' WHERE email = '" << whereEmail
       << "' " << endl;
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        cout << "Updated successfully\n";
    } else {
        cout << "Update unsuccessful\n" << mysql_error(connection) << endl;
    }

}


void DatabaseHandler::deleteUser(const string &email) {
    stringstream ss;
    ss << "DELETE FROM users WHERE email = '" << email << "' " << endl;
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        cout << "Deleted successfully\n";
    } else {
        cout << "Update unsuccessful\n" << mysql_error(connection) << endl;
    }

}

void DatabaseHandler::addNewUser(const string &name, const string &password, const string &email, const string &role) {
    stringstream ss;
    // Query here (WRITE)
    ss << "INSERT INTO users(name,password,email,role) VALUES ('" << name << "','" << password << "','" << email
       << "','" << role << "' )" << endl;
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        cout << "Created successfully\n";
    } else {
        cout << "Creation unsuccessful\n" << mysql_error(connection) << endl;
    }
}


//
//
//Case specific
//
long int DatabaseHandler::newCase(CaseFileAttributes &details) {
    long int caseNumber;
    stringstream ss;
    ss
            << "INSERT INTO cases(lawyerEmail,department,nextCourseOfAction,defendant,claimant,district,caseStatus,previousHearingDate,nextHearingDate,courtName,judgeName,lawyerName) VALUES ('"
            << details.lawyerEmail << "', '" << details.department << "', '" << details.nextCourseOfAction << "', '"
            << details.defendantName << "', '" << details.claimantName << "', '" << details.district << "', '"
            << details.caseStatus << "', '" << details.previousHearingDate << "', '" << details.nextHearingDate
            << "', '" << details.courtName << "', '" << details.judgeName << "', ' ')" << endl;
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        state = mysql_query(connection, " SELECT MAX( caseNumber ) FROM cases");
        if (state == 0) {
            delete[] res;
            res = nullptr;
            res = mysql_store_result(connection);
            while ((row = mysql_fetch_row(res))) {
                caseNumber = stoi(row[0]);
            }
        }

    } else {
        caseNumber = -1;
        cout << "Write to database failed\n" <<
             mysql_error(connection) << endl;
    }
    return caseNumber;
}

void DatabaseHandler::editCaseData(const string &columnToEdit, const string &newData, long int caseNumber) {
    stringstream ss;
    ss << "UPDATE cases SET " << columnToEdit << " = '" << newData << "' WHERE caseNumber = " << caseNumber << " "
       << endl;
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        cout << "Updated successfully\n";
    } else {
        cout << "Update unsuccessful\n" << mysql_error(connection) << endl;
    }
}

void DatabaseHandler::updateCaseStatus(const string &caseStatus, long int caseNumber) {
    string column = "caseStatus";
    this->editCaseData(column, caseStatus, caseNumber);
}

void DatabaseHandler::assignCaseToALawyer(const string &lawyerName, long int caseNumber) {
    string column = "lawyerName";
    this->editCaseData(column, lawyerName, caseNumber);
}

void DatabaseHandler::setNewCourseOfAction(const string &nextCourseOfAction, long int caseNumber) {
    string column = "nextCourseOfAction";
    this->editCaseData(column, nextCourseOfAction, caseNumber);
}


//
bool DatabaseHandler::checkCaseExists(long int caseNumber) {
    bool exists = false;
    //query here (READ)
    stringstream ss;
    ss << "SELECT * FROM cases WHERE caseNumber =" << caseNumber << endl;
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        delete[] res;
        res = nullptr;
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            if (stoi(row[0]) == caseNumber) {
                exists = true;
            }
        }
    } else {
        cout << mysql_error(connection) << endl;
    }
    return exists;
}


void DatabaseHandler::getCaseFileInfo(long int caseNumber, CaseFileAttributes &caseDetails) {


    stringstream ss;
    ss << "SELECT * FROM cases WHERE caseNumber = " << caseNumber << endl;
    int state = mysql_query(connection, "SELECT * FROM cases");
    if (state == 0) {
        res = nullptr;
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            caseDetails.lawyerEmail = row[1];
            caseDetails.department = row[2];
            caseDetails.nextCourseOfAction = row[3];
            caseDetails.defendantName = row[4];
            caseDetails.claimantName = row[5];
            caseDetails.district = row[6];
            caseDetails.caseStatus = row[7];
            caseDetails.previousHearingDate = row[8];
            caseDetails.nextHearingDate = row[9];
            caseDetails.courtName = row[10];
            caseDetails.judgeName = row[11];
            caseDetails.lawyerNAme = row[12];
        }
    } else {
        cout << "query failed\n" << mysql_error(connection) << endl;
    }
}

string DatabaseHandler::getDataForOneColumn(const string &column, long int caseNumber) {
    string data = " ", query;

    stringstream ss;
    ss << "SELECT " << column << " FROM cases WHERE caseNumber = " << caseNumber << endl;
    query = ss.str();
    int sate = mysql_query(connection, query.c_str());
    if (sate == 0) {
        delete[] res;
        res = nullptr;
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            data = row[0];
        }
    } else {
        cout << "Query failed\n" << mysql_error(connection) << endl;

    }
    return data;
}

void DatabaseHandler::displayCasesForAParticularLawyer(const string &lawyerEmail) {
    stringstream ss;
    ss << "SELECT * FROM cases WHERE lawyerEmail = '" << lawyerEmail << "' AND caseStatus <> 'closed'" << endl;
    string query = ss.str();
    int sate = mysql_query(connection, query.c_str());
    if (sate == 0) {
        delete[] res;
        res = nullptr;
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            cout << "---------- Case Number " << row[0] << " ----------\n";
            cout << "Department: " << row[2] << endl;
            cout << "Next course of action: " << row[3] << endl;
            cout << "Defendant: " << row[4] << endl;
            cout << "Claimant: " << row[5] << endl;
            cout << "District: " << row[6] << endl;
            cout << "Case Status: " << row[7] << endl;
            cout << "Previous hearing day = " << row[8] << endl;
            cout << "Next hearing day = " << row[9] << endl;
            cout << "Court name: " << row[10] << endl;
            cout << "Judge name: " << row[11] << endl << endl;

        }
    } else {
        cout << "Query failed\n" << mysql_error(connection) << endl;

    }
}

void DatabaseHandler::listUpcomingCases() {
    stringstream ss;
    ss
            << "SELECT caseNumber,lawyerName,claimant,defendant,courtName,judgeName,nextHearingDate FROM cases WHERE nextHearingDate >= CURDATE()";
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        delete[] res;
        res = nullptr;
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            cout << "----------- Case number " << row[0] << " -----------\n";
            cout << "Lawyer Assigned: " << row[1] << endl;
            cout << "Claimant: " << row[2];
            cout << "\nDefendant: " << row[3];
            cout << "\nCourt name: " << row[4];
            cout << "\nJudge name: " << row[5];
            cout << "\nNext hearing day: " << row[6] << endl << endl;
        }
    } else {
        cout << "Query failed.\n " << mysql_error(connection) << endl;
    }
}

void DatabaseHandler::listCaseByDepartment(const string &department) {
    stringstream ss;
    ss
            << "SELECT caseNumber,lawyerName,claimant,defendant,courtName,judgeName,nextHearingDate FROM cases WHERE nextHearingDate >= CURDATE() AND department='"
            << department << "'";
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        delete[] res;
        res = nullptr;
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            cout << "----------- Case number " << row[0] << " -----------\n";
            cout << "Lawyer Assigned: " << row[1] << endl;
            cout << "Claimant: " << row[2];
            cout << "\nDefendant: " << row[3];
            cout << "\nCourt name: " << row[4];
            cout << "\nJudge name: " << row[5];
            cout << "\nNext hearing day: " << row[6] << endl << endl;
        }
    } else {
        cout << "Query failed.\n " << mysql_error(connection) << endl;
    }
}

void DatabaseHandler::getEmailServerCredentials(string &hostname, string &sendersEmail, string &password,
                                                string &senderName, int &port) {
    delete[] res;
    res = nullptr;
    stringstream ss;

    ss << "SELECT * FROM mailServerDetails" << endl;
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            hostname = row[0];
            sendersEmail = row[1];
            password = row[2];
            senderName = row[3];
            port = stoi(row[4]);
        }
    } else {
        cout << "Query failed" << endl <<
             mysql_error(connection) << endl;

    }
}

void
DatabaseHandler::setEmailServerCredentials(const string &hostname, const string &sendersEmail, const string &password,
                                           const string &senderName, const int &port) {
    this->deleteAllDataInTable("mailServerDetails");
    stringstream ss;
    ss << "INSERT INTO mailServerDetails VALUES ('" << hostname << "', '" << sendersEmail << "', '" << password
       << "', '" << senderName << "', " << port << ")" << endl;
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        cout << "Store successfully\n";
    } else {
        cout << "Query failed\n" <<
             mysql_error(connection) << endl;
    }

}

// appointment functions
void DatabaseHandler::displayAvailableSlots(const string &lawyerEmail) {
    stringstream ss;
    ss << "SELECT id,lawyerEmail,startTime,endTime,day,date FROM appointmentSlots WHERE lawyerEmail='" << lawyerEmail <<
       "' AND available=1 AND date >= CURDATE()";
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        delete[] res;
        res = nullptr;
        res = mysql_store_result(connection);
        cout << "Slot ID    |           Lawyer Email           | Start Time | End Time |    Day   |    date    |\n";
        while ((row = mysql_fetch_row(res))) {
            cout << row[0] << " | " << row[1] << " | " << row[2] << " | " << row[3] << " | " << row[4] << " | "
                 << row[5] << " | " << endl;
        }
    }

}

bool DatabaseHandler::checkSlotAvailable(const string &slotId) {
    stringstream ss;
    ss << "SELECT id FROM appointmentSlots WHERE id=" <<slotId;
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        return true;
    } else {
        return false;
    }
}

string DatabaseHandler::bookSlot(const string &slotID, const string &clientEmail, const string &clientName,
                                 const string &caseNumber) {
    string lawyerEmail, startTime, endTime, day, date, appointmentNumber;
    stringstream ss,ss1,ss2,ss3,ss4;
    res = mysql_store_result(connection);
    ss << "SELECT lawyerEmail, startTime, endTime, day, date FROM appointmentSlots WHERE id = " << slotID << endl;
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        delete[] res;
        res = nullptr;
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            lawyerEmail = row[0];
            startTime = row[1];
            endTime = row[2];
            day = row[3];
            date = row[4];
        }
        string lawyerName, role;
        this->getUserNameAndRole(lawyerName, role, lawyerEmail);

        ss1 << "UPDATE appointmentSlots SET available=0 WHERE id=" << slotID;

        query = ss1.str();
        state = mysql_query(connection, query.c_str());
        if (state == 0) {
            string num;

            if (caseNumber == " "){
                num = "0" ;
            }else {
                num = caseNumber;
            }
            ss2
                    << "INSERT INTO appointments(slotID,date,startTime,endTime,lawyerEmail,clientEmail,clientName,caseNumber) VALUES (" << slotID<<", '"
                    << date << "', '" << startTime << "', '" << endTime << "', '" << lawyerEmail << "', '"
                    << clientEmail << "', '" << clientName << "'," << num << ")" << endl;

            query = ss2.str();
            state = mysql_query(connection, query.c_str());
            if (state == 0) {

                ss3 << "SELECT MAX(id) FROM appointments";

                query = ss3.str();
                if (mysql_query(connection, query.c_str()) == 0) {
                    delete[] res;
                    res = nullptr;
                    res = mysql_store_result(connection);
                    while ((row = mysql_fetch_row(res))) {
                        appointmentNumber = row[0];
                    }
                } else {
                    appointmentNumber = "-1";
                    cout << "Query failed\n";
                    cout << mysql_error(connection) << endl;
                }
            } else {
                appointmentNumber = "-1";
                cout << "Query failed\n";
                cout << mysql_error(connection) << endl;
            }
        } else {
            appointmentNumber = "-1";
            cout << "Query failed\n";
            cout << mysql_error(connection) << endl;
        }
    } else {
        appointmentNumber = "-1";
        cout << "Query failed\n";
        cout << mysql_error(connection) << endl;
    }

    return appointmentNumber;
}

void DatabaseHandler::getAppointmentDetails(const string &appointmentNumber, string &startTime,
                                            string &endTime, string &date) {
    stringstream ss;
    ss << "SELECT startTime,endTime,date FROM appointments WHERE id=" << appointmentNumber;

    string query = ss.str();
    if (mysql_query(connection, query.c_str()) == 0) {
        delete[] res;
        res = nullptr;
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            startTime = row[0];
            endTime = row[1];
            date = row[2];
        }
    } else {
        cout << "Query failed\n";
        cout << mysql_error(connection) << endl;
    }

}


void DatabaseHandler::displayUpcomingAppointments() {
    stringstream ss;
    ss << "SELECT * from appointments WHERE date>=CURDATE()";
    string query = ss.str();
    if (mysql_query(connection, query.c_str()) == 0) {
        delete[] res;
        res = nullptr;
        res = mysql_store_result(connection);
        cout
                << "| Appointment ID | Creation date and time | Scheduled date | scheduled time |     Lawyer Email    |    Client Email   |       Client Name      |    Case Number   |\n";
        while ((row = mysql_fetch_row(res))) {
            cout << row[0] << " | " << row[1] << " " << row[2] << " | " << row[3] << " | " << row[4] << " - " << row[5]
                 << " | " << row[6] << " | " << row[7] << " | " << row[8] << " | " << row[9] << " | " << endl;
        }

    } else {
        cout << "Query failed\n";
        cout << mysql_error(connection) << endl;

    }
}

void DatabaseHandler::displayUpcomingAppointments(const string &lawyerEmail) {
    stringstream ss;
    ss << "SELECT * from appointments WHERE date>=CURDATE() AND lawyerEmail='" << lawyerEmail << "'";
    string query = ss.str();
    if (mysql_query(connection, query.c_str()) == 0) {
        delete[] res;
        res = nullptr;
        res = mysql_store_result(connection);
        cout
                << "| Appointment ID | Creation date and time | Scheduled date | scheduled time |     Lawyer Email    |    Client Email   |       Client Name      |    Case Number   |\n";
        while ((row = mysql_fetch_row(res))) {
            cout << row[0] << " | " << row[1] << " " << row[2] << " | " << row[3] << " | " << row[4] << " - " << row[5]
                 << " | " << row[6] << " | " << row[7] << " | " << row[8] << " | " << row[9] << " | " << endl;
        }

    } else {
        cout << "Query failed\n";
        cout << mysql_error(connection) << endl;

    }
}

string DatabaseHandler::getClientEmail(const string &appointmentNumber) {
    stringstream ss;
    ss << "SELECT clientEmail from appointments WHERE id=" << appointmentNumber;
    string query = ss.str();
    string email = "-1";
    if (mysql_query(connection, query.c_str()) == 0) {
        delete[] res;
        res = nullptr;
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            email = row[0];
        }

    } else {
        cout << "Query failed\n";
        cout << mysql_error(connection) << endl;

    }

    return email;
}
#include "../email-system/EmailFunctions.h"

void DatabaseHandler::deleteAppointment(const string &appointmentNumber) {
    string slotID;
    stringstream ss,ss1,ss2;
    ss << "SELECT slotID FROM appointments WHERE id=" << appointmentNumber;
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        delete[] res;
        res = nullptr;
        res = mysql_store_result(connection);
        while ((row = mysql_fetch_row(res))) {
            slotID = row[0];
        }

        ss1 << "DELETE FROM appointments WHERE id = " << appointmentNumber;

        query = ss1.str();
        state = mysql_query(connection, query.c_str());
        if (state == 0) {


            ss2 << "UPDATE appointmentSlots SET available=1 WHERE id=" << slotID;
            query = ss2.str();
            state = mysql_query(connection, query.c_str());
            if (state == 0) {
                cout << "Delete successfully\n";
                //sending email by using function in email class
                EmailFunctions emailFunctions;
                emailFunctions.loadCredentials(instance);
                string dumb = " ", subject = "Appointment Deleted";
                stringstream sss;
                sss << "Your appointment has been deleted. \n" << "Appointment number : " << appointmentNumber << endl;
                emailFunctions.sendEmail(this->getClientEmail(appointmentNumber), dumb, subject, ss.str());
            } else {
                cout << "Query failed\n";
                cout << mysql_error(connection) << endl;
            }
        } else {
            cout << "Query failed\n";
            cout << mysql_error(connection) << endl;
        }
    } else {
        cout << "Query failed\n";
        cout << mysql_error(connection) << endl;

    }
}


void DatabaseHandler::displaySlots() {
    stringstream ss;
    ss
            << "SELECT id,lawyerEmail,startTime,endTime,day,date FROM appointmentSlots WHERE available=1 AND date >= CURDATE()";
    string query = ss.str();
    int state = mysql_query(connection, query.c_str());
    if (state == 0) {
        delete[] res;
        res = nullptr;
        res = mysql_store_result(connection);
        cout << "Slot ID    |           Lawyer Email           | Start Time | End Time |    Day   |    date    |\n";
        while ((row = mysql_fetch_row(res))) {
            cout << row[0] << " | " << row[1] << " | " << row[2] << " | " << row[3] << " | " << row[4] << " | "
                 << row[5] << " | " << endl;
        }
    }
}

#include "../include-headers/Date.h"

void DatabaseHandler::createSlots() {
    cout << "Enter lawyer email for which you want to create slots: ";
    string email;
    getline(cin, email);
    if (this->checkUserExists(email)) {
        cout << "Number of slots to create: ";
        string nOfSlots;
        getline(cin, nOfSlots);
        for (int i = 1; i <= stoi(nOfSlots); i++) {
            cout << "##### Slot " << i << " #####\n";
            Date date;
            cout << "Enter date\n ";
            cin >> date;
            cout << "Enter Start Time (24 hour clock) hours: ";
            int startTimeHour, startTimeMinutes, endTimeHour, endTimeMinutes;
            cin >> startTimeHour;
            while (startTimeHour < 0 || startTimeHour > 23) {
                cout << "Invalid hours. Please re-enter: ";
                cin >> startTimeHour;
            }
            cout << "Enter Start Time minutes: ";
            cin.ignore();
            cin >> startTimeMinutes;
            while (startTimeMinutes < 0 || startTimeMinutes > 59) {
                cout << "Invalid Minutes. Please re-enter: ";
                cin >> startTimeMinutes;
            }
            cout << "Enter End Time (24 hour clock) hours: ";

            cin >> endTimeHour;
            while (endTimeHour < 0 || endTimeHour > 23) {
                cout << "Invalid hours. Please re-enter: ";
                cin >> endTimeHour;
            }
            cout << "Enter Start Time minutes: ";

            cin >> endTimeMinutes;
            while (endTimeMinutes < 0 || endTimeMinutes > 59) {
                cout << "Invalid Minutes. Please re-enter: ";
                cin >> endTimeMinutes;
            }
            cout << "Enter day: ";
            string day;

            // credit of this code goes to faiqa
            string weekday[7] = {"monday", "tuesday", "wednesday", "thursday", "friday", "saturday", "sunday"};

            bool invalid = true;
            cin.ignore();
            do {
                getline(cin, day);
                for (int j = 0; j < 7; j++) {
                    if (weekday[j] == day) {
                        invalid = false;
                        break;
                    }
                }
                if (invalid) {
                    cout << "Invalid day entered. Re-enter: ";
                }
            } while (invalid);
            stringstream ss;
            ss << "INSERT INTO appointmentSlots(lawyerEmail,startTime,endTime,day,date,available) VALUES ('" << email
               << "', '" << startTimeHour << ":" << startTimeMinutes << "', '" << endTimeHour << ":" << endTimeMinutes
               << "', '" << day << "', '" << date.getDateInString() << "',1)";
            string query = ss.str();
            if (mysql_query(connection, query.c_str()) == 0) {
                cout << "Slot created successfully\n";
            } else {
                cout << "Query error\n" << mysql_error(connection) << endl;

            }
        }
    } else {
        cout << "user does not exit\n";
    }

}

void DatabaseHandler::deleteSlot() {
    cout << "Enter slot ID: ";
    string id;
    getline(cin, id);
    cout << "Are you sure? (Y/N): ";
    string opt;
    getline(cin, opt);
    if (opt == "Y" || opt == "y") {
        stringstream ss;
        ss << "DELETE FROM appointmentSlots WHERE id=" << id;
        string query = ss.str();
        if (mysql_query(connection, query.c_str()) == 0) {
            cout << "Deleted successfully\n";
        } else {
            cout << "Slot does not exist\n";
        }
    }
}

