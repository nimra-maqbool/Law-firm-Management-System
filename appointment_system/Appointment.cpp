//
// Created by hp on 5/19/2022.
//

#include "Appointment.h"

void AppointmentFunctions::new_Appointment() {
    cout << "\nEnter Lawyer Email: ";
    getline(cin, LawyerEmail);
    handler->displayAvailableSlots(LawyerEmail);
    cout << endl;
    cout << "Book or not ? (Enter 'Y' to proceed or any other character to cancel): ";
    string opt;
    getline(cin, opt);
    if (opt == "y" || opt == "Y") {
        cout << "Enter slot ID: ";
        string slotID;
        getline(cin, slotID);
        if (handler->checkSlotAvailable(slotID)) {
            cout << "\nEnter client Name:  ";
            getline(cin, ClientName);
            cout << "\nEnter client Email Address: ";
            getline(cin, ClientEmail);
            cout << "Case number (press enter if no case) : ";
            string caseNumber;
            getline(cin, caseNumber);

            if (caseNumber != "") {

                while (!handler->checkCaseExists(stoi(caseNumber))) {
                    cout << "Invalid case number entered. Please re-enter: ";
                    getline(cin, caseNumber);
                }
            } else {
                caseNumber = " ";
            }
            string apmntNumber = handler->bookSlot(slotID, ClientEmail, ClientName, caseNumber);
            if (apmntNumber != "-1"){
                string startTime, endTime, date;
                handler->getAppointmentDetails(apmntNumber, startTime, endTime, date);
                EmailFunctions email;
                email.loadCredentials(handler);
                string subject = "Your appointment has been scheduled";
                stringstream ss;
                ss << "Dear " << ClientName << ", your appointment has been scheduled with us for " << startTime << " to "
                   << endTime << endl << "On date: "
                   << date << endl << "Appointment number: " << apmntNumber << endl;

                email.sendEmail(ClientEmail, ClientName, subject, ss.str());

                cout << "Appointment created successfully. Appointment number: " << apmntNumber << endl;
            }

        }

    }
}

void AppointmentFunctions::DisplayAppointment() {
    handler->displayUpcomingAppointments();

}

void AppointmentFunctions::edit_Appointment() {
    cout << "\nEnter your Appointment Number: ";
    string number;
    getline(cin,number);
    cout << "DISCLAIMER: APPOINTMENT WILL BE FIRST DELETED AND THEN A NEW APPOINTMENT WILL BE CREATED\n";
    cout << "Enter 'Y' to continue or any other character to cancel: ";
    string opt;
    getline(cin,opt);
    if (opt == "Y" || opt == "y"){
        handler->deleteAppointment(number);
        this->new_Appointment();
    }
}

string AppointmentFunctions::dayToday() {
    string day;
    time_t tim;
    tm *ptr;
    int y;
    int m;
    int d;
    cout << "\nEnter Month(number): ";
    cin >> m;
    cout << "\nEnter day: ";
    cin >> d;
    char weekday[7][20] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};

    time(&tim);
    ptr = localtime(&tim);

    // tm_year is time since 1900
    ptr->tm_year = y - 1900;
    ptr->tm_mon = m - 1;
    ptr->tm_mday = d;

    mktime(ptr);
    cout << "on your entered day: " << m << "/" << d << "/" << y << "\nDay will be: "
         << weekday[ptr->tm_wday];
    day = weekday[ptr->tm_wday];
    if (day == "Sunday") {
        cout << "\nLaw Firm is closed on Sunday!!!";
        cout << "\nEnter Another day";
    }
    return " ";
}

void AppointmentFunctions::DisplayAppointmentForLawyer() {
    string email;
    cout << "Enter your Email address\n";
    getline(cin, email);
    //now fetching the data from database by using his email
    handler->displayUpcomingAppointments(email);

}

void AppointmentFunctions::displayAvailableSlotsForLawyer() {
    string email;
    cout << "Enter lawyer email: ";
    getline(cin, email);
    handler->displayCasesForAParticularLawyer(email);

}

void AppointmentFunctions::displayAvailableSlotsOverall() {
    handler->displaySlots();
}

