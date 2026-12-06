#include <iostream>
#include <set>
#include <algorithm>
#include <iterator>
#include <string>
using namespace std;

set<int> inputSet(string name) {
    set<int> s;
    int n, x;
    cout << name << " жиынының элементтер санын енгізіңіз: ";
    cin >> n;
    cout << n << " бүтін сан енгізіңіз: ";
    for (int i = 0; i < n; i++) {
        cin >> x;
        s.insert(x);
    }
    return s;
}

void printSet(string name, const set<int>& s) {
    cout << name << " (" << s.size() << " элемент) = { ";
    for (int x : s) {
        cout << x << " ";
    }
    cout << "}" << endl;
}

int main() {
    set<int> A = inputSet("A");
    set<int> B = inputSet("B");
    int choice;
    do {
        cout << "\n========= SET ЖИЫНЫН ӨҢДЕУ МӘЗІРІ =========\n";
        cout << "1 - Жиындарды экранға шығару\n";
        cout << "2 - Бірігуі (A U B)\n";
        cout << "3 - Қиылысуы (A ∩ B)\n";
        cout << "4 - Айырмасы (A \\ B)\n";
        cout << "5 - A жиынынан элемент іздеу және өшіру\n";
        cout << "0 - Шығу\n";
        cout << "Таңдауыңыз: ";
        if (!(cin >> choice)) {
            return 0;
        }
        switch (choice) {
            case 1: {
                printSet("A", A);
                printSet("B", B);
                break;
            }
            case 2: {
                set<int> uni;
                set_union(A.begin(), A.end(),
                          B.begin(), B.end(),
                          inserter(uni, uni.begin()));
                printSet("A U B (Бірігуі)", uni);
                break;
            }
            case 3: {
                set<int> inter;
                set_intersection(A.begin(), A.end(),
                                 B.begin(), B.end(),
                                 inserter(inter, inter.begin()));
                printSet("A ∩ B (Қиылысуы)", inter);
                break;
            }
            case 4: {
                set<int> diff;
                set_difference(A.begin(), A.end(),
                               B.begin(), B.end(),
                               inserter(diff, diff.begin()));
                printSet("A \\ B (Айырмасы)", diff);
                break;
            }
            case 5: {
                int key;
                cout << "Ізделетін элементті енгізіңіз: ";
                cin >> key;
                if (A.find(key) != A.end()) {
                    cout << "Элемент табылды.\n";
                    A.erase(key);
                    cout << "Элемент өшірілді.\n";
                    printSet("Жаңартылған A жиыны", A);
                } else {
                    cout << "Элемент табылмады.\n";
                }
                break;
            }
            case 0:
                cout << "Бағдарлама аяқталды.\n";
                break;
            default:
                cout << "Қате таңдау! Қайталап енгізіңіз.\n";
        }
    } while (choice != 0);
    return 0;
}
