
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
using namespace std;

struct Trap {
    string label;
    set<string> applications;
    int comments = 0;
};

struct Fix {
    string place;
    int callers;
};

int main() {
    int n;
    cin >> n;
    vector<Trap> traps;
    map<string, int> index;

    for (int i = 0; i < n; ++i) {
        string app, location, label;
        cin >> app >> location >> label;
        if (!index.count(label)) {
            index[label] = traps.size();
            traps.push_back({label, {}, 0});
        }
        Trap &t = traps[index[label]];
        t.applications.insert(app);
        ++t.comments;
    }

    int m;
    cin >> m;
    map<string, vector<Fix>> fixes;
    for (int i = 0; i < m; ++i) {
        string label, place;
        int callers;
        cin >> label >> place >> callers;
        fixes[label].push_back({place, callers});
    }

    int library = 0, local = 0, avoided = 0, broken = 0;

    for (const Trap &t : traps) {
        int k = t.applications.size();
        if (k < 2) {
            cout << t.label << " LOCAL " << k << '\n';
            ++local;
            continue;
        }

        ++library;
        avoided += t.comments;
        const Fix *best = nullptr;
        for (const Fix &f : fixes[t.label])
            if (!best || f.callers < best->callers)
                best = &f;

        cout << t.label << " BIBLIOTHEQUE " << k;
        if (best) {
            cout << " CORRIGER " << best->place
                 << " CASSE " << best->callers;
            broken += best->callers;
        } else {
            cout << " CORRIGER AUCUN";
        }
        cout << '\n';
    }

    cout << "BIBLIOTHEQUE " << library << '\n';
    cout << "LOCAUX " << local << '\n';
    cout << "COMMENTAIRES_EVITES " << avoided << '\n';
    cout << "CASSE_TOTAL " << broken << '\n';
}
