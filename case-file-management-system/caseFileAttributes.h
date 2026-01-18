//
// Created by Waleed Hussain on 5/27/2022.
//

#ifndef LAW_FIRM_CASE_MANAGEMENT_SYSTEM_CASEFILEATTRIBUTES_H
#define LAW_FIRM_CASE_MANAGEMENT_SYSTEM_CASEFILEATTRIBUTES_H

class CaseFileAttributes {
public:
    string department;
    string claimantName;
    string defendantName;
    string district;
    string previousHearingDate;
    string nextHearingDate;
    string judgeName;
    string courtName;
    long int caseNumber;
    string lawyerNAme;
    string caseStatus;
    string lawyerEmail;
    string nextCourseOfAction;

    CaseFileAttributes() {
        department = " ";
        claimantName = " ";
        defendantName = " ";
        district = " ";
        previousHearingDate = " ";
        nextHearingDate = " ";
        judgeName = " ";
        courtName = " ";
        caseNumber = 0;
        lawyerNAme = " ";
        caseStatus = " ";
        lawyerEmail = " ";
        nextCourseOfAction = " ";
    }

    void display() const {
        cout << "########## CASE NUMBER " << caseNumber << " ##########\n";
        cout << "CLAIMANT NAME :" << claimantName << endl;
        cout << "DEFENDANT NAME :" << defendantName << endl;
        cout << "DEPARTMENT NAME :" << department << endl;
        cout << "DISTRICT NAME :" << district << endl;
        cout << "LAST HEARING :" << previousHearingDate << endl;
        cout << "NEXT HEARING  :" << nextHearingDate << endl;
        cout << "COURT NAME  :" << courtName << endl;
        cout << "JUDGE NAME  :" << judgeName << endl;
        cout << "ASSIGNED LAWYER: " << lawyerNAme << endl;
        cout << "LAWYER EMAIL: " << lawyerEmail << endl << endl;
    }
};

#endif //LAW_FIRM_CASE_MANAGEMENT_SYSTEM_CASEFILEATTRIBUTES_H
