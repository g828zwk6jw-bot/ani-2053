
#include <iostream>
#include <string>
#include <set>
using namespace std;

int main() {
    int n;
    cin >> n;

    int fichiers = 0;
    long long regles = 0;
    long long glue = 0;
    set<string> dossiers;

    for (int i = 0; i < n; i++) {
        string chemin, genre;
        long long lignes;

        cin >> chemin >> lignes >> genre;

        if (genre == "PROJET") {
            continue;
        }

        fichiers++;

        if (genre == "REGLES") {
            regles += lignes;
        } else if (genre == "GLUE") {
            glue += lignes;
        }

        size_t position = chemin.find_last_of('/');

        if (position == string::npos) {
            dossiers.insert(".");
        } else {
            dossiers.insert(chemin.substr(0, position));
        }
    }

    long long total = regles + glue;

    cout << "FICHIERS " << fichiers << '\n';
    cout << "LIGNES " << total << '\n';
    cout << "REGLES " << regles << '\n';
    cout << "GLUE " << glue << '\n';

    cout << "RAPPORT ";

    if (regles == 0 && glue == 0) {
        cout << "AUCUN\n";
    } else if (regles == 0) {
        cout << "SANS_REGLES\n";
    } else if (glue == 0) {
        cout << "SANS_GLUE\n";
    } else if (glue >= regles) {
        long long k = (2 * glue + regles) / (2 * regles);
        cout << "1:" << k << '\n';
    } else {
        long long k = (2 * regles + glue) / (2 * glue);
        cout << k << ":1\n";
    }

    cout << "DOSSIERS " << dossiers.size() << '\n';

    if (fichiers == 0) {
        cout << "LECTURE AUCUNE\n";
    } else if (dossiers.size() >= 2) {
        cout << "LECTURE PAR_DOSSIERS\n";
    } else {
        cout << "LECTURE BOUT_EN_BOUT\n";
    }

    return 0;
}
