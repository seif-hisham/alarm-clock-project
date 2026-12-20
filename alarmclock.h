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
class alarmclock {
private:
    unordered_map<string, alarm> alrm;
    priority_queue<alarm, vector<alarm>, greater<alarm>> alarms;
    time_t lastTick;

public:
    int currentH;
    int currentM;
    alarmclock() {
        time_t now = time(nullptr);
        tm t;
        localtime_s(&t, &now);
        currentH = t.tm_hour;
        currentM = t.tm_min;
        lastTick = now - t.tm_sec;
        loadAlarms();
    }
    void addAlarm(string label, int hours, int minutes) {
        if (alrm.find(label) != alrm.end()) {
            cout << "alarm label is already taken try again\n";
            return;
        }
        if (hours < currentH || (hours == currentH && minutes <= currentM)) {
            cout << "that time already passed\n";
            return;
        }
        if (hours > 23) {
            cout << "wrong hours \n";
            return;
        }
        alarm a(label, hours, minutes);
        alrm[label] = a;
        alarms.push(a);
        saveAlarms();
    }
    void editAlarm(string label, int newh, int newm) {
        if (newh > 23 || newh < 0 || newm > 59 || newm < 0) {
            cerr << "invalid time \n";
            return;
        }
        for (auto& x : alrm) {
            if (label == x.first) {
                alarm a(label, newh, newm);
                x.second = a;
                alarms.push(a);
                alarms = priority_queue<alarm, vector<alarm>, greater<alarm>>();
                alarms.push(x.second);
                saveAlarms();
                return;
            }
        }
        cout << "alarm not found \n";
    }
    void canceLAlarm(string label) {
        if (alrm.find(label) == alrm.end()) {
            cerr << "alarm not found\n";
            return;
        }
        alrm.erase(label);
        alarms = priority_queue<alarm, vector<alarm>, greater<alarm>>();
        for (const auto& x : alrm) {
            alarms.push(x.second);
            
        }
        saveAlarms();
    }
    void runClock() {
        while (time(nullptr) - lastTick >= 60) {
            lastTick += 60;
            if (currentH == 23 && currentM == 59) {
                currentH = 0;
                currentM = 0;
            }
            else if (currentH != 23 && currentM == 59) {
                currentH++;
                currentM = 0;
            }
            else
                currentM++;
            while (!alarms.empty() && alarms.top().hours == currentH && alarms.top().minutes == currentM) {
                alarm a = alarms.top();
                alarms.pop();
                ring(a);
            }
        }
    }
    void snooze(alarm a) {
        a.addminuts(5);
        alrm[a.label] = a;
        alarms.push(a);
    }
    void ring(alarm a) {
        a.displayalarm();
        Beep(1000, 1000);
        cout << " snooze 5 minutes ? (y, n) : ";
        char x;
        cin >> x;
        if (x == 'y')
            snooze(a);
        else {
            alrm.erase(a.label);
        }
        saveAlarms();
    }
    void showAlarms() {
        for (auto& x : alrm) {
            x.second.displayalarm();
        }
        if (alrm.empty())
            cerr << "\nthere is no alarms\n";
    }
void saveAlarms() {
    ofstream out("alarms.txt");                 
    for (auto& x : alrm) {
        out << x.second.label << " " << x.second.hours << " " << x.second.minutes << "\n";
    }
}

void loadAlarms() {
    ifstream in("alarmsss.txt");                  
    string label;
    int h, m;
    while (in >> label >> h >> m) {             
        if (h < currentH || (h == currentH && m <= currentM))
            continue;                           
        alarm a(label, h, m);
        alrm[label] = a;                        
        alarms.push(a);                         
    }
}
};
