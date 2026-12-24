
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <algorithm>
#include <cctype>
using namespace std;

string lowerWord(string word) {
    for (char& c : word) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (uc >= 'A' && uc <= 'Z')
            c = static_cast<char>(uc - 'A' + 'a');
    }
    return word;
}

bool isLetterOrDigit(unsigned char c) {
    if (isalnum(c)) return true;

    // UTF-8 continuation and leading bytes are kept
    // as part of French accented words.
    return c >= 128;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const set<string> excuses = {
        "désolé", "désolée", "désolés",
        "malheureusement", "pardon", "excusez", "hélas"
    };

    const set<string> promises = {
        "bientôt", "prochaine", "prochainement",
        "futur", "future", "ultérieurement"
    };

    const set<string> jargon = {
        "texture", "sérialiser", "sérialisation",
        "importer", "instance", "compiler",
        "pointeur", "mémoire", "bibliothèque", "shader"
    };

    string line;
    int lineCount = 0;
    int excuseCount = 0;
    int promiseCount = 0;
    int jargonCount = 0;

    while (getline(cin, line)) {
        bool empty = true;

        for (unsigned char c : line) {
            if (!isspace(c)) {
                empty = false;
                break;
            }
        }

        if (empty) continue;

        ++lineCount;

        vector<string> words;
        string word;

        for (unsigned char c : line) {
            if (isLetterOrDigit(c)) {
                word += static_cast<char>(c);
            } else {
                if (!word.empty()) {
                    words.push_back(lowerWord(word));
                    word.clear();
                }
            }
        }

        if (!word.empty())
            words.push_back(lowerWord(word));

        bool hasExcuse = false;
        bool hasPromise = false;
        bool hasJargon = false;

        for (const string& w : words) {
            if (excuses.count(w))
                hasExcuse = true;

            if (promises.count(w))
                hasPromise = true;

            if (jargon.count(w))
                hasJargon = true;

            if (w.size() == 4 &&
                w[0] == '2' && w[1] == '0' &&
                isdigit(static_cast<unsigned char>(w[2])) &&
                isdigit(static_cast<unsigned char>(w[3]))) {
                hasPromise = true;
            }
        }

        if (hasExcuse) ++excuseCount;
        if (hasPromise) ++promiseCount;
        if (hasJargon) ++jargonCount;

        if (!hasExcuse && !hasPromise && !hasJargon) {
            cout << lineCount << " OK\n";
        } else {
            cout << lineCount;

            if (hasExcuse) cout << " EXCUSE";
            if (hasPromise) cout << " PROMESSE";
            if (hasJargon) cout << " JARGON";

            cout << '\n';
        }
    }

    cout << "LIGNES " << lineCount << '\n';
    cout << "EXCUSES " << excuseCount << '\n';
    cout << "PROMESSES " << promiseCount << '\n';
    cout << "JARGONS " << jargonCount << '\n';

    cout << "LONGUEUR "
         << (lineCount > 20 ? "TROP_LONG" : "OK") << '\n';

    string verdict;

    if (lineCount == 0)
        verdict = "VIDE";
    else if (excuseCount == 0 &&
             promiseCount == 0 &&
             jargonCount == 0 &&
             lineCount <= 20)
        verdict = "HONNETE";
    else
        verdict = "A_RECRIRE";

    cout << "VERDICT " << verdict << '\n';

    return 0;
}
