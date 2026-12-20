#pragma once
#include <iostream>
#include <iomanip>
#include <windows.h>
#include <ctime>
#include<unordered_map>
#include<queue>
#include<vector>
#include<fstream>
using namespace std;
class alarm {
public:
    int hours;
    int minutes;
    string label;
    alarm() {}
    alarm(string label, int hours, int minutes) {
        this->label = label;
        this->hours = hours;
        this->minutes = minutes;
    }
    void displayalarm() {
        cout << label << " / " << hours << ":"
            << setfill('0') << setw(2) << minutes
            << setfill(' ') << "\n";
    }
    void addminuts(int m) {
        minutes += m;
        if (minutes > 59) {
            minutes -= 60;
            if (hours != 23 && hours < 23)
                hours++;
            else
                hours = 0;

        }
    }
    bool operator>(const alarm& other) const {
        if (hours != other.hours) return hours > other.hours;
        return minutes > other.minutes;
    }
};
