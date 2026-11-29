
#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

int main() {
    string name;
    string docWord, docTime;
    string backupWord, backupTime;
    string lockWord, lockStatus;

    int proposals = 0;
    int deletions = 0;
    int readOnly = 0;

    while (cin >> name
               >> docWord >> docTime
               >> backupWord >> backupTime
               >> lockWord >> lockStatus) {

        string action;

        if (lockStatus == "PRIS") {
            action = "LECTURE_SEULE";
            readOnly++;
        }
        else if (backupTime == "-") {
            if (docTime == "-") {
                action = "PLANCHE_VIDE";
            } else {
                action = "OUVRIR_DOCUMENT";
            }
        }
        else if (docTime == "-") {
            action = "PROPOSER SANS_NOM";
            proposals++;
        }
        else {
            long long doc = stoll(docTime);
            long long backup = stoll(backupTime);

            if (backup <= doc) {
                action = "EFFACER_SECOURS";
                deletions++;
            }
            else {
                long long difference = backup - doc;

                long long minutes = difference / 60;
                long long seconds = difference % 60;

                cout << name << " PROPOSER "
                     << minutes << ":"
                     << setw(2) << setfill('0')
                     << seconds << '\n';

                proposals++;
                continue;
            }
        }

        cout << name << " " << action << '\n';
    }

    cout << "PROPOSES " << proposals << '\n';
    cout << "EFFACES " << deletions << '\n';
    cout << "LECTURE_SEULE " << readOnly << '\n';

    return 0;
}
