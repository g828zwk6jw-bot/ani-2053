
#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string texture;
    int W, H;

    cin >> texture >> W >> H;

    vector<vector<int>> original(H, vector<int>(W));

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            cin >> original[y][x];
        }
    }

    int k;
    cin >> k;

    int aveugles = 0;
    int echecs = 0;

    for (int t = 0; t < k; t++) {
        string nom, flip;
        cin >> nom >> flip;

        vector<vector<int>> obtained(H, vector<int>(W));

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                cin >> obtained[y][x];
            }
        }

        vector<vector<int>> expected(H, vector<int>(W));

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                int sx = x;
                int sy = y;

                if (flip == "X" || flip == "XY")
                    sx = W - 1 - x;

                if (flip == "Y" || flip == "XY")
                    sy = H - 1 - y;

                expected[y][x] = original[sy][sx];
            }
        }

        bool found = false;
        int px = 0, py = 0, attendu = 0;

        for (int y = 0; y < H && !found; y++) {
            for (int x = 0; x < W; x++) {
                if (expected[y][x] != original[y][x]) {
                    px = x;
                    py = y;
                    attendu = expected[y][x];
                    found = true;
                    break;
                }
            }
        }

        if (!found) {
            cout << nom << " AVEUGLE\n";
            aveugles++;
            continue;
        }

        int differences = 0;

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                if (obtained[y][x] != expected[y][x])
                    differences++;
            }
        }

        cout << nom << " PIXEL "
             << px << " " << py
             << " ATTENDU " << attendu << " ";

        if (differences == 0) {
            cout << "OK\n";
        } else {
            cout << "ECHEC " << differences << "\n";
            echecs++;
        }
    }

    cout << "AVEUGLES " << aveugles << '\n';
    cout << "ECHECS " << echecs << '\n';

    return 0;
}

