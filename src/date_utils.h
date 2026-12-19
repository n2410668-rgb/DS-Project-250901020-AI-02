/**
 * @file date_utils.h
 * @brief Conversion between calendar dates and the day index stored in the records.
 *
 * Day index 0 is 01-01-2023, day index 1 is 02-01-2023, and so on (leap years included).
 * The records store the day index; the menu lets the user type a normal date (DD MM YYYY)
 * and prints dates in DD-MM-YYYY form.
 */
#pragma once
#include <iostream>
using namespace std;

const int START_YEAR = 2023;        // day index 0 = 01-01-2023

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInYear(int year) {
    if (isLeapYear(year)) {
        return 366;
    }
    return 365;
}

int daysInMonth(int month, int year) {
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}

// True if d-m-y is a real calendar date (for example 29-02-2023 is not).
bool isValidDate(int d, int m, int y) {
    return y >= 1 && y <= 9999 && m >= 1 && m <= 12 && d >= 1 && d <= daysInMonth(m, y);
}

// Date -> day index. Returns -1 if the date is invalid or earlier than 01-01-2023.
int dateToDay(int d, int m, int y) {
    if (!isValidDate(d, m, y) || y < START_YEAR) {
        return -1;
    }
    int day = 0;
    for (int year = START_YEAR; year < y; year++) {     // whole years before y
        day = day + daysInYear(year);
    }
    for (int month = 1; month < m; month++) {           // whole months before m
        day = day + daysInMonth(month, y);
    }
    return day + d - 1;
}

// Day index -> date.
void dayToDate(int day, int& d, int& m, int& y) {
    y = START_YEAR;
    while (day >= daysInYear(y)) {
        day = day - daysInYear(y);
        y++;
    }
    m = 1;
    while (day >= daysInMonth(m, y)) {
        day = day - daysInMonth(m, y);
        m++;
    }
    d = day + 1;
}

// Prints a day index as DD-MM-YYYY.
void printDate(int day) {
    int d, m, y;
    dayToDate(day, d, m, y);
    if (d < 10) cout << "0";
    cout << d << "-";
    if (m < 10) cout << "0";
    cout << m << "-" << y;
}
