
#include <iostream>
#include <string>
#include <vector>
#include <set>
using namespace std;

int main() {
    vector<string> membres;
    vector<string> methodesPubliques;
    set<string> membresVus;
    set<string> methodesVues;
    set<string> appelants;
    long long corpsEvites = 0;

    string ligne;

    while (getline(cin, ligne)) {
        if (ligne.empty()) continue;

        string type;
        string nom;
        string acces;

        size_t pos = ligne.find(' ');
        type = ligne.substr(0, pos);

        if (type == "MEMBRE") {
            nom = ligne.substr(pos + 1);

            if (membresVus.insert(nom).second) {
                membres.push_back(nom);
            }
        }
        else if (type == "METHODE") {
            size_t pos2 = ligne.find(' ', pos + 1);
            nom = ligne.substr(pos + 1, pos2 - pos - 1);
            acces = ligne.substr(pos2 + 1);

            if (acces == "PUBLIQUE" &&
                methodesVues.insert(nom).second) {
                methodesPubliques.push_back(nom);
            }
        }
        else if (type == "CORPS") {
            size_t pos2 = ligne.find(' ', pos + 1);
            corpsEvites += stoll(ligne.substr(pos2 + 1));
        }
        else if (type == "APPEL") {
            nom = ligne.substr(pos + 1);
            appelants.insert(nom);
        }
    }

    cout << "POSSEDE " << membres.size();
    for (const string& m : membres) {
        cout << " " << m;
    }
    cout << '\n';

    bool moteur = false;
    set<string> applications;

    for (const string& chemin : appelants) {
        if (chemin.find("Engine/") == 0 ||
            chemin.find("Kernel/") == 0) {
            moteur = true;
        }
        else if (chemin.find("Applications/") == 0) {
            size_t debut = 13;
            size_t fin = chemin.find('/', debut);

            if (fin != string::npos) {
                applications.insert(
                    chemin.substr(debut, fin - debut)
                );
            }
        }
    }

    cout << "APPELE_PAR ";

    if (appelants.empty()) {
        cout << "PERSONNE";
    }
    else if (moteur) {
        cout << "MOTEUR";
    }
    else if (applications.size() == 1) {
        cout << "UNE_APPLICATION "
             << *applications.begin();
    }
    else {
        cout << "APPLICATIONS " << applications.size();
    }
    cout << '\n';

    cout << "APPELANTS " << appelants.size() << '\n';

    cout << "PROMET " << methodesPubliques.size();
    for (const string& m : methodesPubliques) {
        cout << " " << m;
    }
    cout << '\n';

    cout << "CORPS_EVITES " << corpsEvites << '\n';

    cout << "VERDICT "
         << (membres.size() <= 3 ? "SIMPLE" : "RICHE")
         << '\n';

    return 0;
}
