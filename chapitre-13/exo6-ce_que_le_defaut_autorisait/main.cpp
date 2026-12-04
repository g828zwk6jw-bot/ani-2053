
#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string label;
    int W, H;

    cin >> label >> W >> H;

    int cx, cy, zoom;
    cin >> label >> cx >> cy >> label >> zoom;

    int n;
    cin >> n;

    int repares = 0;
    int casses = 0;
    int intacts = 0;

    for (int i = 0; i < n; i++) {
        string nom, genre;
        int x, y;

        cin >> nom >> genre >> x >> y;

        int intendedX, intendedY;
        int givenX, givenY;

        if (genre == "MONDE") {
            intendedX = (x - cx) * zoom + W / 2;
            intendedY = (y - cy) * zoom + H / 2;

            givenX = x;
            givenY = y;
        }
        else if (genre == "MAIN") {
            intendedX = (x - cx) * zoom + W / 2;
            intendedY = (y - cy) * zoom + H / 2;

            givenX = intendedX;
            givenY = intendedY;
        }
        else {
            intendedX = x;
            intendedY = y;

            givenX = x;
            givenY = y;
        }

        int avantX = givenX;
        int avantY = givenY;

        int apresX = (givenX - cx) * zoom + W / 2;
        int apresY = (givenY - cy) * zoom + H / 2;

        bool rightBefore =
            (avantX == intendedX && avantY == intendedY);

        bool rightAfter =
            (apresX == intendedX && apresY == intendedY);

        string statut;

        if (rightBefore && rightAfter) {
            statut = "INTACT";
            intacts++;
        }
        else if (!rightBefore && rightAfter) {
            statut = "REPARE";
            repares++;
        }
        else {
            statut = "CASSE";
            casses++;
        }

        cout << nom
             << " AVANT " << avantX << " " << avantY
             << " APRES " << apresX << " " << apresY
             << " " << statut << '\n';
    }

    cout << "REPARES " << repares << '\n';
    cout << "CASSES " << casses << '\n';
    cout << "INTACTS " << intacts << '\n';

    return 0;
}
