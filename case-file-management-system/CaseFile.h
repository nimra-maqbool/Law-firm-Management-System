#ifndef LAW_FIRM_CASE_MANAGEMENT_SYSTEM_CASEFILE_H
#define LAW_FIRM_CASE_MANAGEMENT_SYSTEM_CASEFILE_H

#include "../include-headers/include-std.h"


#include "../database/DatabaseHandler.h"

class CaseFileManagement {
private:
    string opt;                                                                         //declaring opt
    DatabaseHandler *handler;                                 //creating a pointer object in the private data members
public:
    explicit CaseFileManagement(DatabaseHandler *db) {                          //passing that pointer to the constructor
        opt = " ";
        handler = db;                                                       //copying
    }

    // write and append functions
    void newCase();

    void editCaseData();

    void updateCaseStatus();

    void assignCaseToALawyer();                                             //defining

    void setNewCourseOfAction();

    // retrieve and display functions
    void displayCaseInfo();

    void displayCaseInfo(long int caseNumber);

    void displayCaseStatus();

    void displayCasesForAParticularLawyer();

    void listUpcomingCases();
//    void myCasesMenu();
};


#endif //LAW_FIRM_CASE_MANAGEMENT_SYSTEM_CASEFILE_H

