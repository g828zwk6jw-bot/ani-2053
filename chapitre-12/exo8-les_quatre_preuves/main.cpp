
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int beforeWarnings, afterWarnings;
    int totalTests, failedTests;
    int h, w;

    cin >> ws;
    string word;

    cin >> word >> beforeWarnings >> afterWarnings;
    cin >> word >> totalTests >> failedTests;
    cin >> word >> h >> w;

    vector<string> before(h), after(h);

    for (int i = 0; i < h; i++) {
        cin >> before[i];
    }

    for (int i = 0; i < h; i++) {
        cin >> after[i];
    }

    string usage;
    cin >> word >> usage;

    int cost = 0;
    int failedProof = 0;

    // Proof 1: Compilation
    cost += 30;

    if (afterWarnings > beforeWarnings) {
        cout << "1 COMPILATION ECHEC +"
             << afterWarnings - beforeWarnings << '\n';
        failedProof = 1;
    } else {
        cout << "1 COMPILATION OK\n";
    }

    // Proof 2: Tests
    if (failedProof == 0) {
        cost += 60;

        if (totalTests == 0) {
            cout << "2 TESTS ECHEC AUCUN_TEST\n";
            failedProof = 2;
        } else if (failedTests > 0) {
            cout << "2 TESTS ECHEC "
                 << failedTests << '\n';
            failedProof = 2;
        } else {
            cout << "2 TESTS OK "
                 << totalTests << '\n';
        }
    } else {
        cout << "2 TESTS NON_JOUEE\n";
    }

    // Proof 3: Captures
    if (failedProof == 0) {
        cost += 180;

        int differences = 0;
        int firstLine = 0;
        int firstColumn = 0;

        for (int i = 0; i < h; i++) {
            for (int j = 0; j < w; j++) {
                if (before[i][j] != after[i][j]) {
                    differences++;

                    if (firstLine == 0) {
                        firstLine = i + 1;
                        firstColumn = j + 1;
                    }
                }
            }
        }

        if (differences > 0) {
            cout << "3 CAPTURES ECHEC "
                 << differences << " "
                 << firstLine << " "
                 << firstColumn << '\n';
            failedProof = 3;
        } else {
            cout << "3 CAPTURES OK\n";
        }
    } else {
        cout << "3 CAPTURES NON_JOUEE\n";
    }

    // Proof 4: Usage
    if (failedProof == 0) {
        cost += 600;

        if (usage == "PLAINTE") {
            cout << "4 USAGE ECHEC\n";
            failedProof = 4;
        } else {
            cout << "4 USAGE OK\n";
        }
    } else {
        cout << "4 USAGE NON_JOUEE\n";
    }

    cout << "COUT " << cost << '\n';

    if (failedProof == 0) {
        cout << "VERDICT RIEN_CASSE\n";
    } else {
        cout << "VERDICT CASSE " << failedProof << '\n';
    }

    return 0;
}
