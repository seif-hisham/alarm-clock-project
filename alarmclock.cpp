#include "alarmclock.h"
#include <conio.h>
#include<string>
int main() {
    int x;
    alarmclock a;
    bool run = true;
    cout << "clock started, press any key to open the menu \n";
    do {
        a.runClock();
        if (!_kbhit()) {
            cout << "\r" << a.currentH << " : " << setfill('0') << setw(2) << a.currentM << setfill(' ') << flush;
            Sleep(2000);
            continue;
        }
        _getch();
        cout << "\n1 - add new alarm \n2 - edit alarm \n3 - delete alarm \n4 - show pending alarms \n5 - exit \n";
        cin >> x;
        string name;
        switch (x) {
        case 1:
            int h, m;
            cout << "label : ";
            cin >> name;
            cout << "hours : ";
            cin >> h;
            cout << "minutes :  ";
            cin >> m;
            a.addAlarm(name, h, m);
            break;
        case 2:
            cout << "enter the alarm's label and new hours and minutes : ";
            int newh, newm;
            cin >> name >> newh >> newm;
            a.editAlarm(name, newh, newm);
            break;
        case 3:
            cout << "enter the label of the alarm you want to delete : ";
            cin >> name;
            a.canceLAlarm(name);
            break;
        case 4:
            a.showAlarms();
            break;
        case 5:
            run = false;
            break;
        default:
            cout << "enter a valid option \n";
            break;
        }

    } while (run);

}
