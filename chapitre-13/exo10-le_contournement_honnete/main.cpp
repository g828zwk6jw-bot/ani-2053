
#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int descendre = 0;
    int contourner = 0;
    int chercher = 0;
    int honnetes = 0;

    for (int i = 0; i < n; i++) {
        string nom;
        string mot, droit, temoin, genre;
        string commentaire, reversible, retrait;
        int correction, livraison, fichiers;

        cin >> nom;
        cin >> mot >> droit;
        cin >> mot >> temoin;
        cin >> mot >> genre;
        cin >> mot >> correction;
        cin >> mot >> livraison;
        cin >> mot >> fichiers;
        cin >> mot >> commentaire;
        cin >> mot >> reversible;
        cin >> mot >> retrait;

        string decision;
        string qualite = "";

        // Apply the decision rules in the required order
        if (droit == "NON") {
            decision = "CONTOURNER";
        }
        else if (temoin == "NON") {
            decision = "CHERCHER";
        }
        else if (correction > livraison) {
            decision = "CONTOURNER_ET_TICKET";
        }
        else {
            decision = "DESCENDRE";
        }

        // Count the decision and judge workarounds
        if (decision == "DESCENDRE") {
            descendre++;
        }
        else if (decision == "CHERCHER") {
            chercher++;
        }
        else {
            contourner++;

            // Check the comment first
            if (commentaire == "NON") {
                qualite = "SILENCIEUX";
            }
            else if (fichiers > 1 || reversible == "NON") {
                qualite = "DEUXIEME_COUCHE";
            }
            else if (retrait == "NON") {
                qualite = "SANS_RETRAIT";
            }
            else {
                qualite = "HONNETE";
                honnetes++;
            }
        }

        cout << nom << " " << decision;

        if (!qualite.empty()) {
            cout << " " << qualite;
        }

        if (genre == "CONCEPTION" && decision != "CHERCHER") {
            cout << " ANNONCER";
        }

        cout << '\n';
    }

    cout << "DESCENDRE " << descendre << '\n';
    cout << "CONTOURNER " << contourner << '\n';
    cout << "CHERCHER " << chercher << '\n';
    cout << "HONNETES " << honnetes << '\n';

    return 0;
}
