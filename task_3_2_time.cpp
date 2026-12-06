#include <iostream>
#include <cstdlib>
#include <iomanip>
#include <string>
using namespace std;

struct Time {
    int hours;
    int minutes;
    int seconds;
};

bool isValidTime(const Time &t) {
    return (t.hours >= 0 && t.hours <= 23) &&
           (t.minutes >= 0 && t.minutes <= 59) &&
           (t.seconds >= 0 && t.seconds <= 59);
}

int toSeconds(const Time &t) {
    return t.hours * 3600 + t.minutes * 60 + t.seconds;
}

int compareTime(const Time &t1, const Time &t2) {
    int sec1 = toSeconds(t1);
    int sec2 = toSeconds(t2);
    if (sec1 < sec2) return -1;
    if (sec1 > sec2) return 1;
    return 0;
}

Time getDifference(const Time &t1, const Time &t2) {
    int diffSec = abs(toSeconds(t1) - toSeconds(t2));
    Time diff;
    diff.hours = diffSec / 3600;
    diff.minutes = (diffSec % 3600) / 60;
    diff.seconds = diffSec % 60;
    return diff;
}

void inputTime(Time &t, string text) {
    while (true) {
        cout << text << " (сағат минут секунд): ";
        if (!(cin >> t.hours >> t.minutes >> t.seconds)) {
            if (cin.eof()) exit(0);
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[Қате!] Бүтін сан енгізіңіз!\n";
            continue;
        }
        if (isValidTime(t))
            break;
        cout << "[Қате!] Сағат 0-23, минут пен секунд "
             << "0-59 аралығында болуы тиіс!\n";
    }
}

void printTime(const Time &t) {
    cout << setfill('0')
         << setw(2) << t.hours << ":"
         << setw(2) << t.minutes << ":"
         << setw(2) << t.seconds;
}

int main() {
    Time t1, t2;
    inputTime(t1, "Бірінші уақытты (t1) енгізіңіз");
    inputTime(t2, "Екінші уақытты (t2) енгізіңіз");
    cout << "\n================ НӘТИЖЕЛЕР ================\n";
    cout << "Бірінші уақыт (t1) : ";
    printTime(t1);
    cout << "\nЕкінші уақыт (t2)  : ";
    printTime(t2);
    cout << "\nСалыстыру          : ";
    int result = compareTime(t1, t2);
    if (result == -1)
        cout << "t1 уақыты t2-ден ЕРТЕРЕК.";
    else if (result == 1)
        cout << "t1 уақыты t2-ден КЕШІРЕК.";
    else
        cout << "Екі уақыт ТЕҢ.";
    Time diff = getDifference(t1, t2);
    cout << "\nУақыт айырмашылығы : ";
    printTime(diff);
    cout << " (" << diff.hours << " сағ, "
         << diff.minutes << " мин, "
         << diff.seconds << " сек)\n";
    cout << "============================================\n";
    return 0;
}
