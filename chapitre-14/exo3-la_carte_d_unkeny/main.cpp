
#include <iostream>
#include <string>
#include <map>
using namespace std;

int main() {
    map<string, int> directories;
    int racine = 0;
    int fichiers = 0;

    string chemin;

    while (cin >> chemin) {
        fichiers++;

        size_t position = chemin.find('/');

        if (position == string::npos) {
            racine++;
        } else {
            string dossier = chemin.substr(0, position);
            directories[dossier]++;
        }
    }

    cout << "";

    for (const auto& entry : directories) {
        cout << entry.first << " " << entry.second << '\n';
    }

    cout << "RACINE " << racine << '\n';
    cout << "DOSSIERS " << directories.size() << '\n';
    cout << "FICHIERS " << fichiers << '\n';

    string deborde = "AUCUN";

    if (directories.size() >= 2) {
        int maximum = 0;
        int secondMaximum = 0;
        string candidat;

        for (const auto& entry : directories) {
            if (entry.second > maximum) {
                secondMaximum = maximum;
                maximum = entry.second;
                candidat = entry.first;
            } else if (entry.second > secondMaximum) {
                secondMaximum = entry.second;
            }
        }

        if (maximum >= 6 && maximum >= 3 * secondMaximum) {
            deborde = candidat;
        }
    }

    cout << "DEBORDE " << deborde << '\n';

    return 0;
}
