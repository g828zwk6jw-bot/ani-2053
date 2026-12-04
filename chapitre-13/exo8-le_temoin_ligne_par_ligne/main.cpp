
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Ligne {
    int numero;
    string auteur;
    vector<int> dependances;
    string texte;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string ligne;

    // Read the defect description
    getline(cin, ligne);

    istringstream def(ligne);
    string mot;
    int r;

    def >> mot >> r;

    vector<int> defaut(r);

    for (int i = 0; i < r; i++) {
        def >> defaut[i];
    }

    // Read the number of program lines
    getline(cin, ligne);

    while (ligne.empty() && !cin.eof()) {
        getline(cin, ligne);
    }

    int n;
    istringstream nombre(ligne);
    nombre >> n;

    vector<Ligne> lignes(n + 1);
    vector<bool> gardee(n + 1, true);

    // Read every program line
    for (int i = 1; i <= n; i++) {
        getline(cin, ligne);

        istringstream iss(ligne);

        int k, d;
        string auteur;

        iss >> k >> auteur >> d;

        lignes[k].numero = k;
        lignes[k].auteur = auteur;

        for (int j = 0; j < d; j++) {
            int dep;
            iss >> dep;
            lignes[k].dependances.push_back(dep);
        }

        // Preserve the complete remaining text
        getline(iss, lignes[k].texte);

        if (!lignes[k].texte.empty() &&
            lignes[k].texte[0] == ' ') {
            lignes[k].texte.erase(0, 1);
        }
    }

    int essais = 0;
    int refus = 0;
    vector<int> decisives;

    // Try removing lines from last to first
    for (int k = n; k >= 1; k--) {
        essais++;

        gardee[k] = false;

        // First check whether the program still compiles
        bool compile = true;

        for (int i = 1; i <= n && compile; i++) {
            if (!gardee[i]) {
                continue;
            }

            for (int dep : lignes[i].dependances) {
                if (!gardee[dep]) {
                    compile = false;
                    break;
                }
            }
        }

        if (!compile) {
            gardee[k] = true;
            refus++;
            continue;
        }

        // Then check whether the defect has disappeared
        bool defautPresent = true;

        for (int d : defaut) {
            if (!gardee[d]) {
                defautPresent = false;
                break;
            }
        }

        if (!defautPresent) {
            gardee[k] = true;
            decisives.push_back(k);
        }
    }

    // Print the remaining lines in order
    int nombreGardees = 0;

    for (int i = 1; i <= n; i++) {
        if (gardee[i]) {
            cout << i << " " << lignes[i].texte << '\n';
            nombreGardees++;
        }
    }

    cout << "LIGNES " << nombreGardees << '\n';
    cout << "ESSAIS " << essais << '\n';
    cout << "REFUS " << refus << '\n';

    sort(decisives.begin(), decisives.end());

    cout << "DECISIVES";

    for (int k : decisives) {
        cout << " " << k;
    }

    cout << '\n';

    // Find the smallest decisive APP line
    int premiereLigneAPP = -1;

    for (int k : decisives) {
        if (lignes[k].auteur == "APP") {
            premiereLigneAPP = k;
            break;
        }
    }

    if (premiereLigneAPP != -1) {
        cout << "VERDICT REGARDEZ_LIGNE "
             << premiereLigneAPP << '\n';
    } else {
        cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }

    return 0;
}
