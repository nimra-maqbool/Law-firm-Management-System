//
// Created by hp on 5/19/2022.
//

#ifndef MAIN_CPP_APPOINTMENT_H
#define MAIN_CPP_APPOINTMENT_H


#include <ctime>
#include "../email-system/EmailFunctions.h"
#include "../database/DatabaseHandler.h"
#include "../include-headers/include-std.h"
#include "../email-system/EmailFunctions.h"

class AppointmentFunctions {
private:
    DatabaseHandler *handler;
    string ClientName;
    string time1;
    string ClientEmail;
    string LawyerEmail;
    string appointmentNumber;

public:
    explicit AppointmentFunctions(DatabaseHandler *db) {
        handler = db;
    }

    void new_Appointment();    //asking user all data to make the first slot of appointment

    string dayToday(); //asking user to enter month and day then calculating data

    void DisplayAppointmentForLawyer(); //showing appointment of only one lawyer by using his email

    void DisplayAppointment();    //displaying appointment for a day

    void edit_Appointment(); //giving option to the user to change the date of appointment

    void DeleteAppointment() {     //deleting the specific appointment for the lawyer
        cout << "\nEnter the email of the lawyer: ";
        getline(cin, LawyerEmail);
        //fetching data of appointments from database using this email
        handler->displayUpcomingAppointments(LawyerEmail);
        cout << "Enter appointment number for the appointment to delete or press enter to cancel: ";
        string number, opt;
        getline(cin, number);
        if (number != ""){

            cout << "Enter 'Y' to confirm deletion. Enter 'N' to decline: ";
            getline(cin, opt);
            if (opt == "Y" || opt == "y") {
                string clientEmail, clientName, date, dumbData;
                handler->getAppointmentDetails(number, dumbData, dumbData, date);
                handler->deleteAppointment(number);




            }

        }
    }

    void displayAvailableSlotsForLawyer();
    void displayAvailableSlotsOverall();
};


#endif //MAIN_CPP_APPOINTMENT_H
