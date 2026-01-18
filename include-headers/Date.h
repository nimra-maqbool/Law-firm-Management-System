//
// Created by Lenovo on 5/29/2022.
//

#ifndef _DATE_H
#define _DATE_H

#include "include-std.h"
#include <ctime>

class Date {
private:
    int month;
    int day;
    int year;
    string wDay;
    tm *localTime;
    int dateToday, currentMonth, currentYear;
    string wDayToday;

    static bool checkLeapYear(int year) {
        if (year % 100 == 0 && year == 0 || year % 400 == 0) {
            return true;
        } else {
            return false;
        }
    }

    int offsetOfDays(int dday, int mmonth, int yyear) {
        int offset = dday;
        switch (mmonth - 1) {
            case 11:
                offset += 30;
            case 10:
                offset += 31;
            case 9:
                offset += 30;
            case 8:
                offset += 31;
            case 7:
                offset += 31;
            case 6:
                offset += 30;
            case 5:
                offset += 31;
            case 4:
                offset += 30;
            case 3:
                offset += 31;
            case 2:
                offset += 28;
            case 1:
                offset += 31;
        }
        if (checkLeapYear(yyear) && month > 2) {
            offset += 1;
        }
        return offset;
    }

    void revoffsetDays(int offset, int y, int *d, int *m) {
        int month[13] = {0, 31, 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31};

        if (checkLeapYear(y))
            month[2] = 29;

        int i;
        for (i = 1; i <= 12; i++) {
            if (offset <= month[i])
                break;
            offset = offset - month[i];
        }

        *d = offset;
        *m = i;
    }

    // Add x days to the given date.
    void addDays(int d1, int m1, int y1, int x, int &dOut, int &mOut, int &yOut) {
        int offset1 = offsetOfDays(d1, m1, y1);
        int remDays = checkLeapYear(y1) ? (366 - offset1) : (365 - offset1);

        // y2 is going to store result year and
        // offset2 is going to store offset days
        // in result year.
        int y2, offset2;
        if (x <= remDays) {
            y2 = y1;
            offset2 = offset1 + x;
        } else {
            // x may store thousands of days.
            // We find correct year and offset
            // in the year.
            x -= remDays;
            y2 = y1 + 1;
            int y2days = checkLeapYear(y2) ? 366 : 365;
            while (x >= y2days) {
                x -= y2days;
                y2++;
                y2days = checkLeapYear(y2) ? 366 : 365;
            }
            offset2 = x;
        }


    }


public:
    Date() {
        month = 0;
        day = 0;
        year = 0;
        wDay = " ";
        time_t now = time(nullptr);
        localTime = localtime(&now);
        dateToday = localTime->tm_mday;
        currentMonth = localTime->tm_mon + 1;
        currentYear = localTime->tm_year + 1900;
        if (localTime->tm_wday == 0){
            wDayToday = "Sunday";
        }else if (localTime->tm_wday == 1){
            wDayToday = "Monday";
        }else if (localTime->tm_wday == 2){
            wDayToday = "Tuesday";
        } else if (localTime->tm_wday == 3){
            wDayToday = "Wednesday";
        }else if (localTime->tm_wday == 4){
            wDayToday = "Thursday";
        } else if (localTime->tm_wday == 5){
            wDayToday = "Friday";
        } else if (localTime->tm_wday == 6){
            wDayToday = "Saturday";
        }
    }

    void displayDate() {
        cout << "DATE = " << day << "-" << month << "-" << year << localTime->tm_wday << endl;
    }

    void useCurrentDate() {
        day = dateToday;
        month = currentMonth;
        year = currentYear;

    }

    string getDateInString() const{
        stringstream ss;
        ss << year << "-"<< month << "-" << day;

        return ss.str();
    }

    friend ostream &operator<<(ostream &os, Date &d){
        cout << "DATE = ";
        os << d.day << "-" << d.month << "-" << d.year << endl;
        return os;
    }

    friend istream &operator>>(istream &is, Date &d){
        cout << "ENTER YEAR = ";
        is >> d.year;
        cout << "ENTER MONTH = ";
        is >> d.month;
        while (d.month < 1 || d.month > 12) {
            cout << "Invalid. Please re-enter: ";
            is >> d.month;
        }
        int nDays;
        if (d.month == 1 || d.month == 3 || d.month == 5 ||
            d.month == 7 || d.month == 8 || d.month == 10 ||
            d.month == 12) {
            nDays = 31;
        } else if (d.month == 2) {
            if (Date::checkLeapYear(d.year)) {
                nDays = 29;
            } else {
                nDays = 28;
            }
        } else {
            nDays = 30;
        }
        cout << "ENTER DATE = ";
        is >> d.day;

        while (d.day < 0 || d.day > nDays) {
            cout << "Invalid. Re-enter: ";
            is >> d.day;
        }
        return is;
    }

};




#endif //_DATE_H
