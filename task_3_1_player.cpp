#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Player {
    string nickname;
    int level;
    int hp;
    double attackPower;
};

void inputPlayer(Player &p, int number) {
    cout << "\n" << number << "-кейіпкердің мәліметтері:\n";
    cout << "Лақап атын енгізіңіз: ";
    cin >> p.nickname;
    cout << "Деңгейін енгізіңіз: ";
    cin >> p.level;
    cout << "HP санын енгізіңіз: ";
    cin >> p.hp;
    cout << "Шабуыл күшін енгізіңіз: ";
    cin >> p.attackPower;
}

void printPlayers(const Player players[], int size) {
    cout << "\n========== ОЙЫН КЕЙІПКЕРЛЕРІНІҢ КҮЙІ ==========\n";
    cout << "Лақап аты\tДеңгей\tHP\tШабуыл күші\n";
    cout << "--------------------------------------------------\n";
    for (int i = 0; i < size; i++) {
        cout << players[i].nickname << "\t\t"
             << players[i].level << "\t"
             << players[i].hp << "\t"
             << fixed << setprecision(1)
             << players[i].attackPower << endl;
    }
    cout << "==================================================\n";
}

void attack(Player &attacker, Player &defender) {
    if (attacker.hp <= 0 || defender.hp <= 0) {
        cout << "Жеңілген кейіпкер шайқасқа қатыса алмайды!\n";
        return;
    }
    int damage = static_cast<int>(attacker.attackPower);
    defender.hp -= damage;
    if (defender.hp < 0) {
        defender.hp = 0;
    }
    cout << "\n>>> " << attacker.nickname
         << " (" << attacker.level << "-деңгей) ---> "
         << defender.nickname
         << " кейіпкеріне шабуыл жасады! [-"
         << damage << " HP]\n";
    cout << "Нәтиже: " << defender.nickname
         << " кейіпкерінің қалған HP = "
         << defender.hp;
    if (defender.hp == 0) {
        cout << " (ЖЕҢІЛДІ!)";
    }
    cout << endl;
}

void levelUp(Player &p) {
    if (p.hp <= 0) {
        cout << "Кейіпкер жеңілген!\n";
        return;
    }
    p.level++;
    p.hp += 20;
    p.attackPower += 5.5;
    cout << "\n[+] " << p.nickname
         << " жаңа " << p.level
         << "-деңгейге көтерілді!"
         << " (+20 HP, +5.5 Шабуыл күші)\n";
}

void showList(Player players[], int size) {
    for (int i = 0; i < size; i++) {
        cout << i + 1 << " - "
             << players[i].nickname << endl;
    }
}

int main() {
    const int size = 3;
    Player players[size];
    cout << "===== ОЙЫН КЕЙІПКЕРЛЕРІ =====\n";
    for (int i = 0; i < size; i++) {
        inputPlayer(players[i], i + 1);
    }
    cout << "\nОЙЫН БАСТАЛДЫ! Бастапқы статистика:\n";
    printPlayers(players, size);
    int choice;
    do {
        cout << "\n========= ОЙЫН МӘЗІРІ =========\n";
        cout << "1 - Кейіпкерлердің статистикасы\n";
        cout << "2 - Шабуыл жасау\n";
        cout << "3 - Кейіпкердің деңгейін көтеру\n";
        cout << "0 - Ойынды аяқтау\n";
        cout << "Таңдауыңыз: ";
        if (!(cin >> choice)) {
            return 0;
        }
        switch (choice) {
            case 1:
                printPlayers(players, size);
                break;
            case 2: {
                int a, d;
                showList(players, size);
                cout << "Шабуыл жасайтын кейіпкер: ";
                cin >> a;
                cout << "Қорғанатын кейіпкер: ";
                cin >> d;
                if (a >= 1 && a <= size &&
                    d >= 1 && d <= size && a != d) {
                    attack(players[a - 1], players[d - 1]);
                } else {
                    cout << "Қате таңдау!\n";
                }
                break;
            }
            case 3: {
                int p;
                showList(players, size);
                cout << "Кейіпкерді таңдаңыз: ";
                cin >> p;
                if (p >= 1 && p <= size) {
                    levelUp(players[p - 1]);
                } else {
                    cout << "Қате таңдау!\n";
                }
                break;
            }
            case 0:
                cout << "\nОЙЫН АЯҚТАЛДЫ! Қорытынды статистика:\n";
                printPlayers(players, size);
                break;
            default:
                cout << "Қате таңдау! Қайталап енгізіңіз.\n";
        }
    } while (choice != 0);
    return 0;
}
