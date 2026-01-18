//
// Created by Lenovo on 5/18/2022.
//

#include "CaseFile.h"

void CaseFileManagement::newCase() {
    CaseFileAttributes caseDetails;                                                 //creating case file attributes object to access the variables
    do {
        cout << "IS IT A TRANSFER CASE OR NOT?\n"                               //asking the option
                "IF IT IS TRANSFER THEN ENTER 1 ELSE 2 or ENTER 3 to exit\n"
                "Your selection: ";

        getline(cin, opt);
        if (opt == "1" || opt == "2") {         //checking if the user enter 1 or 2
            if (opt == "1") {                   //if user enter 1
                cout << "PREVIOUS HEARING DATE (YYYY-MM-DD) (press enter if no day): ";     //asking user
                getline(cin, caseDetails.previousHearingDate);
                cout << "ENTER NEXT HEARING DATE (YYYY-MM-DD) (press enter if no day): ";          //asking user
                getline(cin, caseDetails.nextHearingDate);                  //taking input
                cout << "ENTER JUDGE NAME : ";                                                  //asking user
                getline(cin, caseDetails.judgeName);
                cout << "ENTER COURT NAME : ";                                          //asking user
                getline(cin, caseDetails.courtName);
            }

            cout << "ENTER CLAIMANT NAME : ";                                       //asking user
            getline(cin, caseDetails.claimantName);
            cout << "ENTER DEFENDANT NAME : ";                                              //asking user
            getline(cin, caseDetails.defendantName);
            cout << "ENTER DEPARTMENT : ";
            getline(cin, caseDetails.department);                               //taking input
            cout << "ENTER DISTRICT : ";
            getline(cin, caseDetails.district);

            caseDetails.caseNumber = handler->newCase(caseDetails);              //calling handler function
            if (caseDetails.caseNumber !=
                -1) {                                     //checking if the case number is not -1
                cout << "Your case number is " << caseDetails.caseNumber << endl;           //then displaying

            }
        } else if (opt == "3") {
            cout << "New case file cancelled\n";
        } else {
            cout << "Invalid option selected. Please reselect\n";
        }
    } while (opt != "3");


}


void CaseFileManagement::editCaseData() {
    string columnToEdit;
    string newData;                                         //declaring
    long int caseNumber;
    cout << "ENTER CASE NUMBER = ";                                 //taking case number

    cin >> caseNumber;
    bool exists = handler->checkCaseExists(caseNumber);        //calling the bool function to check that this case exist or not
    cin.ignore();
    if (exists) {                                       //if it exists
        bool change = false;                                         //putting it equal to false
        cout << "WHAT DO YOU WANT TO EDIT?" << endl;
        cout << "1.EDIT CLAIMANT NAME." << endl;
        cout << "2.EDIT DEFENDANT NAME." << endl;                   //taking choice
        cout << "3.EDIT JUDGE NAME." << endl;
        cout << "4.EDIT DEPARTMENT NAME." << endl;
        cout << "5.EDIT COURT NAME." << endl;
        cout << "6.EDIT DISTRICT NAME." << endl;
        cout << "7.EDIT NEXT HEARING." << endl;
        cout << "8.EDIT PREVIOUS HEARING DATE" << endl;
        cout << "9.EXIT." << endl;
        cout << "Your selection: ";                                     //asking option
        getline(cin, opt);
        cout << "Press enter (only) if you don't want to change\n";
        if (opt == "1") {
            cout << "ENTER UPDATED CLAIMANT NAME : ";
            columnToEdit = "claimant";                       //putting it equal to the corresponding table
            change = true;
        } else if (opt == "2") {
            cout << "ENTER DEFENDANT NAME : ";
            columnToEdit = "defendant";                                 //putting it equal to the corresponding table
            change = true;
        } else if (opt == "3") {
            cout << "ENTER JUDGE NAME : ";
            columnToEdit = "judgeName";                             //putting it equal to the corresponding table
            change = true;
        } else if (opt == "4") {
            cout << "ENTER DEPARTMENT : ";
            columnToEdit = "department";                    //putting it equal to the corresponding table
            change = true;
        } else if (opt == "5") {
            cout << "ENTER COURT NAME : ";
            columnToEdit = "courtName";                             //putting it equal to the corresponding table
            change = true;
        } else if (opt == "6") {
            cout << "ENTER DISTRICT : ";
            columnToEdit = "district";                      //putting it equal to the corresponding table
            change = true;
        } else if (opt == "7") {
            cout << "ENTER PREVIOUS HEARING DATE : ";
            columnToEdit = "previousHearingDate";                   //putting it equal to the corresponding table
            change = true;
        } else if (opt == "8") {
            cout << "ENTER NEXT HEARING DATE : ";
            columnToEdit = "nextHearingDate";           //putting it equal to the corresponding table

            change = true;
        } else if (opt == "9") {
            cout << "RETURNING TO PREVIOUS MENU..." << endl;

        } else {
            cout << "YOU HAVE ENTERED INVALID OPTION.." << endl;
        }
        bool usePreviouslyInserted = false;                                 //putting it equal to false
        if (change) {                                   //if change then
            if (columnToEdit != "nextHearingDate" && columnToEdit != "previousHearingDate") {   //checking that column to edit is nkt both of them
                getline(cin, newData);                      //getting input
                if (newData == "\n") {                          //if new data is equal to \n then equaling the use of previously inserted to zero
                    usePreviouslyInserted = true;
                }
            } else {
                if (columnToEdit == "previousHearingDate") {                //checking that if table is equal to previous date
                    getline(cin, newData);
                } else {
                    getline(cin, newData);
                }
            }
            if (!usePreviouslyInserted) {
                handler->editCaseData(columnToEdit, newData, caseNumber); // writing to DB
            } else {
                cout << "Enter was pressed. Data unchanged\n";
            }

        }

    } else {
        cout << "invalid case number\n";
    }
}

void CaseFileManagement::displayCaseInfo() {
    CaseFileAttributes caseDetails;                                     //making object
    cout << "ENTER CASE NUMBER = ";                     //taking input
    cin >> caseDetails.caseNumber;                          //taking input
    if (handler->checkCaseExists(caseDetails.caseNumber)) {                     //if it exists
        handler->getCaseFileInfo(caseDetails.caseNumber, caseDetails);     //then writing
    }
    caseDetails.display();            //calling display function
}

void CaseFileManagement::displayCaseInfo(long caseNumber) {
    CaseFileAttributes caseDetails;                             //making object
    caseDetails.caseNumber = caseNumber;                                    //equaling
    if (handler->checkCaseExists(caseDetails.caseNumber)) {              //if it exists
        handler->getCaseFileInfo(caseDetails.caseNumber, caseDetails);
    }
    caseDetails.display();                                  //calling display function
}

void CaseFileManagement::displayCaseStatus() {
    CaseFileAttributes caseDetails;          //making object
    cout << "ENTER CASE NUMBER = ";
    cin >> caseDetails.caseNumber;                                      //taking input
    if (handler->checkCaseExists(caseDetails.caseNumber)) {
        string column = "caseStatus";                                       //if column is equal to it
        caseDetails.caseStatus = handler->getDataForOneColumn(column, caseDetails.caseNumber);      //calling
        cout << "Current status: " << caseDetails.caseStatus << endl;
    } else {
        cout << "Invalid case number\n";
    }
}

void CaseFileManagement::updateCaseStatus() {
    cout << "Enter case number: ";
    long int caseNumber;                                        //declaring
    cin >> caseNumber;
    cin.ignore();
    bool exists = handler->checkCaseExists(caseNumber);                     //calling function of exist
    if (exists) {                                           //if it exists
        string caseStatus, column = "caseStatus";           //putting the column equal to case status
        caseStatus = handler->getDataForOneColumn(column, caseNumber);      //calling the handler function
        cout << "Current status for this case: " << caseStatus << endl;
        cout << "Do you want to change ? (Enter 'Y' to proceed or any other character to cancel):";
        getline(cin, opt);
        if (opt == "Y" || opt == "y") {
            cout << "ENTER NEW STATUS : ";
            string newStatus;
            getline(cin, newStatus);
            handler->updateCaseStatus(newStatus, caseNumber);                       //calling the handler function
        }

    } else {

        cout << "Invalid case number" << endl;
    }
}

void CaseFileManagement::assignCaseToALawyer() {
    string lawyerName, lawyerEmail;                          //declaring
    long int caseNumber;
    cout << "Enter case number: ";
    cin >> caseNumber;                      //taking input
    bool exists = handler->checkCaseExists(caseNumber);           //calling exist function
    if (exists) {
        cout << "Enter lawyer email: ";
        cin.ignore();
        getline(cin, lawyerEmail);              //taking input
        string role = "lawyer", column = "lawyerEmail";         //setting

        if (handler->checkUserWithRoleExists(lawyerEmail, role)) {
            handler->getUserNameAndRole(lawyerName, role, lawyerEmail);
            handler->assignCaseToALawyer(lawyerName, caseNumber);                   //calling
            handler->editCaseData(column, lawyerEmail, caseNumber);
        } else {
            cout << "Invalid email. Please re-check.\n ";
        }

    } else {

        cout << "Invalid case number" << endl;
    }
}

void CaseFileManagement::setNewCourseOfAction() {
    string nextCourseOfAction, previouslySetCourseOfAction;
    long int caseNumber;
    cout << "Enter case number: ";
    cin >> caseNumber;

    bool exists = handler->checkCaseExists(caseNumber);           //calling exist function
    if (exists) {
        string column = "nextCourseOfAction";
        previouslySetCourseOfAction = handler->getDataForOneColumn(column, caseNumber);
        cout << "Already set next course of action: " << previouslySetCourseOfAction << endl;
        cout << "Do you want to change ? (Enter 'Y' to proceed or any other character to cancel):";
        cin.ignore();
        getline(cin, opt);
        if (opt == "Y" || opt == "y") {
            cout << "ENTER NEXT COURSE OF ACTION : ";
            getline(cin, nextCourseOfAction);
            handler->editCaseData(column, nextCourseOfAction, caseNumber);             //calling
        }
    } else {

        cout << "Invalid case number" << endl;
    }

}

void CaseFileManagement::displayCasesForAParticularLawyer() {
    string lawyerEmail;
    cout << "ENTER LAWYER EMAIL = ";
    getline(cin, lawyerEmail);
    bool exists = handler->checkUserExists(lawyerEmail);                    //calling exist function
    if (exists) {
        handler->displayCasesForAParticularLawyer(lawyerEmail);              //calling handler function to display
    }
}

void CaseFileManagement::listUpcomingCases() {
    handler->listUpcomingCases();
}
//void CaseFileManagement::myCasesMenu() {
//    do {
//        cout << "WHICH OPTION." << endl;
//        cout << "1.DISPLAY MY CASES." << endl;
//        cout << "2.CHANGE CASE STATUS." << endl;
//        cout << "3.SET NEXT COURSE OF ACTION" << endl;
//        cout << "4.DISPLAY CASE FILE INFO." << endl;
//        cout << "5.RETURN TO PREVIOUS MENU." << endl;
//        cout << "6.EXIT." << endl;
//        if (opt == "1") {
//            displayCasesForAParticularLawyer();
//        } else if (opt == "2") {
//            updateCaseStatus();
//        } else if (opt == "3") {
//            displayCaseStatus();
//        } else if (opt == "4") {
//            displayCaseInfo();
//        } else if (opt == "5") {
//            cout << "RETURN TO PREVIOUS MENU." << endl;
//        } else if (opt == "6") {
//            cout << "YOU CHOOSE TO EXIT.." << endl;
//        } else {
//            cout << "YOU HAVE ENTERED INVALID ARGUMENTS.." << endl;
//        }
//    } while (opt != "6");
//}
//






