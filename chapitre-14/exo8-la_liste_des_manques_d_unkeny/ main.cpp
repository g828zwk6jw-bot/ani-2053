
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<string> groups[4];
    int offerts = 0, manques = 0, dettes = 0, ecartes = 0;

    for (int i = 0; i < n; ++i) {
        string type, nom;
        cin >> type >> nom;

        if (type == "QUESTION") {
            string reponse, valeur, cout;
            cin >> reponse >> valeur >> cout;

            if (reponse == "OUI") {
                ++offerts;
                continue;
            }

            ++manques;
            int verdict;

            if (valeur == "FORTE")
                verdict = (cout == "FAIBLE" ? 0 : 1);
            else
                verdict = (cout == "FAIBLE" ? 2 : 3);

            groups[verdict].push_back(nom);
        }
        else if (type == "DETTE") {
            ++dettes;
        }
        else {
            ++ecartes;
        }
    }

    const string labels[] = {
        "MAINTENANT", "DECOUPER", "EN_PASSANT", "JAMAIS"
    };

    int jamais = 0;

    for (int i = 0; i < 4; ++i) {
        for (const string &nom : groups[i]) {
            cout << nom << " " << labels[i] << '\n';
            if (i == 3) ++jamais;
        }
    }

    cout << "OFFERTS " << offerts << '\n';
    cout << "MANQUES " << manques << '\n';
    cout << "DETTES " << dettes << '\n';
    cout << "ECARTES " << ecartes << '\n';

    string liste;
    if (manques == 0)
        liste = "VIDE";
    else if (manques >= 3 && jamais == 0)
        liste = "SANS_REFUS";
    else
        liste = "DECIDEE";

    cout << "LISTE " << liste << '\n';

    return 0;
}
