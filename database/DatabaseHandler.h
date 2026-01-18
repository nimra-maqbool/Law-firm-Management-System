//
// Created by Waleed Hussain on 5/15/2022.
//

#ifndef LAW_FIRM_CASE_MANAGEMENT_SYSTEM_DATABASEHANDLER_H
#define LAW_FIRM_CASE_MANAGEMENT_SYSTEM_DATABASEHANDLER_H

#include "mysql/mysql.h"
#include "DbCredentials.h"
#include "../config/config.h"
#include "../case-file-management-system/caseFileAttributes.h"

class DatabaseHandler {
    MYSQL *connection;
    MYSQL_RES *res;
    MYSQL_ROW row;
    static DatabaseHandler *instance;

    DatabaseHandler();

    friend MYSQL;

    friend class LoginSystem;

public:
    // DB specific
    DbCredentials credentials;

    static DatabaseHandler *createInstance();

    bool makeConnection();

    void setCredentials(DbCredentials &cr);

    void closeConnection();

    void getLawFirmInfo(lawFirmInfo &info);

    void editLawFirmInfo(lawFirmInfo &info);

    bool checkTableIsEmpty(const string &tableName);

    void deleteAllDataInTable(string tableName);

    // general purpose
    void reconnect();

    MYSQL_RES *executeQuery(const string &query);

    void executeQuery(const string &query, MYSQL_RES *r);

    // user management
    bool checkUserNameAndPassword(const string &email, const string &pwd);

    void getUserNameAndRole(string &name, string &role, string &email);

    bool checkUserExists(const string &email);

    bool checkUserWithRoleExists(const string &email, const string &role);

    void updateUsersTable(const string &columnToUpdate, const string &newDataForTheColumn, const string &whereEmail);

    void deleteUser(const string &email);

    void addNewUser(const string &name, const string &password, const string &email, const string &role);

    // cases
    long int newCase(CaseFileAttributes &details);

    void editCaseData(const string &columnToEdit, const string &newData, long caseNumber);

    void updateCaseStatus(const string &caseStatus, long int caseNumber);

    void assignCaseToALawyer(const string &lawyerName, long int caseNumber);

    void setNewCourseOfAction(const string &nextCourseOfAction, long int caseNumber);

    bool checkCaseExists(long int caseNumber);

    void getCaseFileInfo(long int caseNumber, CaseFileAttributes &caseDetails);

    string getDataForOneColumn(const string &column, long int caseNumber);

    void displayCasesForAParticularLawyer(const string &lawyerEmail);

    void listUpcomingCases();

    void listCaseByDepartment(const string &department);

    //email system specific

    void
    getEmailServerCredentials(string &hostname, string &sendersEmail, string &password, string &senderName, int &port);

    void setEmailServerCredentials(const string &hostname, const string &sendersEmail, const string &password,
                                   const string &senderName, const int &port);

    //appointment system

    void displayAvailableSlots(const string &lawyerEmail);
    //bool checkSlotAvailable(const string &lawyerEmail, const string &day, const string &startTime);

    bool checkSlotAvailable(const string &slotId);

    string
    bookSlot(const string &slotID, const string &clientEmail, const string &clientName, const string &caseNumber);

    void getAppointmentDetails(const string &appointmentNumber, string &startTime, string &endTime, string &date);

    void displayUpcomingAppointments();

    void displayUpcomingAppointments(const string &lawyerEmail);

    string getClientEmail(const string &appointmentNumber);

    void deleteAppointment(const string &appointmentNumber);

    void displaySlots();

    void createSlots();

    void deleteSlot();
};


bool checkCredentials(DbCredentials &cr);

#endif //LAW_FIRM_CASE_MANAGEMENT_SYSTEM_DATABASEHANDLER_H
