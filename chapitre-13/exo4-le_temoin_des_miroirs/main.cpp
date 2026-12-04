
#include <iostream>
#include <string>
using namespace std;

int main() {
    string mode;
    getline(cin, mode);

    int n;
    cin >> n;

    bool correction = (mode == "MOTEUR AVEC_CORRECTION");

    int echecs = 0;
    int aveugles = 0;

    for (int i = 0; i < n; i++) {
        string nom;
        int x, y, w, h, fx, fy;

        cin >> nom >> x >> y >> w >> h >> fx >> fy;

        int expectedU0 = fx ? x + w : x;
        int expectedU1 = fx ? x : x + w;

        int expectedV0 = fy ? y + h : y;
        int expectedV1 = fy ? y : y + h;

        int engineU0 = correction ? expectedU0 : x;
        int engineU1 = correction ? expectedU1 : x + w;

        int engineV0 = correction ? expectedV0 : y;
        int engineV1 = correction ? expectedV1 : y + h;

        string verdict;

        if (fx == 0 && fy == 0) {
            verdict = "AVEUGLE";
            aveugles++;
        }
        else if (engineU0 == expectedU0 &&
                 engineV0 == expectedV0 &&
                 engineU1 == expectedU1 &&
                 engineV1 == expectedV1) {
            verdict = "OK";
        }
        else {
            verdict = "ECHEC";
            echecs++;
        }

        cout << nom << " "
             << engineU0 << " "
             << engineV0 << " "
             << engineU1 << " "
             << engineV1 << " "
             << verdict << '\n';
    }

    cout << "ECHECS " << echecs << '\n';
    cout << "AVEUGLES " << aveugles << '\n';

    cout << "DEFAUT_PROUVE "
         << (echecs > 0 ? "OUI" : "NON") << '\n';

    return 0;
}
