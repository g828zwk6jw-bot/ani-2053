
#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string first, second;
    cin >> first >> second;

    bool corrected = (second == "AVEC_CORRECTION");

    int n;
    cin >> n;

    int echecs = 0;
    int aveugles = 0;

    for (int i = 0; i < n; i++) {
        string nom;
        int x, y, w, h, fx, fy;

        cin >> nom >> x >> y >> w >> h >> fx >> fy;

        int u0 = x;
        int v0 = y;
        int u1 = x + w;
        int v1 = y + h;

        if (corrected) {
            if (fx) {
                u0 = x + w;
                u1 = x;
            }

            if (fy) {
                v0 = y + h;
                v1 = y;
            }
        }

        string verdict;

        if (fx == 0 && fy == 0) {
            verdict = "AVEUGLE";
            aveugles++;
        }
        else if (corrected) {
            verdict = "OK";
        }
        else {
            verdict = "ECHEC";
            echecs++;
        }

        cout << nom << " "
             << u0 << " " << v0 << " "
             << u1 << " " << v1 << " "
             << verdict << '\n';
    }

    cout << "ECHECS " << echecs << '\n';
    cout << "AVEUGLES " << aveugles << '\n';
    cout << "DEFAUT_PROUVE "
         << (echecs > 0 ? "OUI" : "NON") << '\n';

    return 0;
}

