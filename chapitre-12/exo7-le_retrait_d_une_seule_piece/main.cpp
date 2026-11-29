
#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

struct Change {
    string name;
    int lines = 0;
    int contacts = 0;
    int touched = 0;
};

int main() {
    vector<Change> changes;

    string line;
    Change current;

    bool hasPatch = false;
    bool hasFile = false;
    bool existingFile = false;
    bool inBlock = false;

    while (getline(cin, line)) {
        if (line.empty()) {
            continue;
        }

        istringstream input(line);
        string first;
        input >> first;

        if (first == "PATCH") {
            if (hasPatch) {
                changes.push_back(current);
            }

            current = Change();
            input >> current.name;

            hasPatch = true;
            hasFile = false;
            inBlock = false;
        }
        else if (first == "FICHIER") {
            string filename;
            string type;

            input >> filename >> type;

            hasFile = true;
            existingFile = (type == "EXISTANT");
            inBlock = false;
        }
        else if (hasPatch && hasFile) {
            char sign = line[0];

            if (sign == '+' || sign == '-') {
                current.lines++;

                if (existingFile) {
                    if (!inBlock) {
                        current.contacts++;
                    }

                    inBlock = true;

                    if (sign == '-') {
                        current.touched++;
                    }
                }
            }
            else if (sign == '=') {
                inBlock = false;
            }
        }
    }

    if (hasPatch) {
        changes.push_back(current);
    }

    if (changes.empty()) {
        cout << "AUCUN\n";
        return 0;
    }

    int safest = 0;
    int shortest = 0;

    for (int i = 0; i < (int)changes.size(); i++) {
        int risk = changes[i].contacts + changes[i].touched;

        string verdict = (changes[i].touched == 0)
                             ? "AJOUT"
                             : "MODIFICATION";

        cout << changes[i].name
             << " LIGNES " << changes[i].lines
             << " CONTACTS " << changes[i].contacts
             << " TOUCHEES " << changes[i].touched
             << " RISQUE " << risk
             << " VERDICT " << verdict << '\n';

        int safestRisk =
            changes[safest].contacts + changes[safest].touched;

        if (risk < safestRisk) {
            safest = i;
        }

        if (changes[i].lines < changes[shortest].lines) {
            shortest = i;
        }
    }

    cout << "LE_PLUS_SUR " << changes[safest].name << '\n';
    cout << "LE_PLUS_COURT " << changes[shortest].name << '\n';

    return 0;
}
