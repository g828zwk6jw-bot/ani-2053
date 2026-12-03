
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int c1, c2, c3, c4;

    string label;
    cin >> label >> c1 >> c2 >> c3 >> c4;

    int n;
    cin >> n;

    int chezVous = 0;
    int enDessous = 0;
    int totalMinutes = 0;

    vector<string> plusUneHeure;

    for (int i = 0; i < n; i++) {
        string nom;
        string arriveLabel, arrive;
        string luLabel, lu;
        string ailleursLabel, ailleurs;
        string temoinLabel, temoin;

        cin >> nom
            >> arriveLabel >> arrive
            >> luLabel >> lu
            >> ailleursLabel >> ailleurs
            >> temoinLabel >> temoin;

        int q = 1;
        int minutes = c1;
        string etage;

        if (arrive == "NON") {
            etage = "CHEZ_VOUS";
        }
        else {
            q = 2;
            minutes += c2;

            if (lu == "NON") {
                etage = "EN_DESSOUS";
            }
            else {
                q = 3;
                minutes += c3;

                if (ailleurs == "ECHOUE") {
                    etage = "EN_DESSOUS";
                }
                else {
                    q = 4;
                    minutes += c4;

                    if (temoin == "REPRODUIT") {
                        etage = "EN_DESSOUS";
                    }
                    else {
                        etage = "CHEZ_VOUS";
                    }
                }
            }
        }

        if (etage == "CHEZ_VOUS") {
            chezVous++;
        } else {
            enDessous++;
        }

        totalMinutes += minutes;

        if (minutes > 60) {
            plusUneHeure.push_back(nom);
        }

        cout << nom << " " << etage << " "
             << q << " " << minutes << "\n";
    }

    cout << "CHEZ_VOUS " << chezVous << "\n";
    cout << "EN_DESSOUS " << enDessous << "\n";
    cout << "MINUTES " << totalMinutes << "\n";

    cout << "PLUS_D_UNE_HEURE";

    if (plusUneHeure.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& nom : plusUneHeure) {
            cout << " " << nom;
        }
    }

    cout << "\n";

    return 0;
}
