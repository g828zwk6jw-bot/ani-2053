
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Fix {
    string name;
    int value;
    int cost;
    int position;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int notes = 0;
    int hesitations = 0;
    int questions = 0;
    int detours = 0;
    int notTried = 0;
    int abandons = 0;
    int cancellations = 0;

    string firstCancellation = "AUCUNE";

    vector<Fix> fixes;
    vector<string> serious;

    string line;

    while (getline(cin, line)) {
        if (line.empty()) continue;

        istringstream in(line);

        string time, genre, name;
        int seconds, value, cost;

        if (!(in >> time >> genre >> seconds
                 >> value >> cost >> name))
            continue;

        // Ignore hesitations shorter than 3 seconds.
        if (genre == "HESITATION" && seconds < 3)
            continue;

        ++notes;

        if (genre == "HESITATION")
            ++hesitations;
        else if (genre == "QUESTION")
            ++questions;
        else if (genre == "CONTOURNEMENT")
            ++detours;
        else if (genre == "NON_ESSAYE")
            ++notTried;
        else if (genre == "ABANDON") {
            ++abandons;
            serious.push_back(name);
        }
        else if (genre == "ANNULATION") {
            ++cancellations;
            if (firstCancellation == "AUCUNE")
                firstCancellation = time;
        }

        // Find or create the fix.
        int index = -1;

        for (int i = 0; i < (int)fixes.size(); ++i) {
            if (fixes[i].name == name) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            fixes.push_back({name, value, cost,
                             (int)fixes.size()});
        } else {
            fixes[index].value =
                max(fixes[index].value, value);
        }
    }

    vector<Fix> sameDay;
    vector<Fix> later;

    for (const Fix& fix : fixes) {
        if (fix.cost <= 5)
            sameDay.push_back(fix);
        else
            later.push_back(fix);
    }

    sort(later.begin(), later.end(),
         [](const Fix& a, const Fix& b) {
             if (a.value != b.value)
                 return a.value > b.value;

             if (a.cost != b.cost)
                 return a.cost < b.cost;

             return a.position < b.position;
         });

    cout << "NOTES " << notes << '\n';
    cout << "HESITATIONS " << hesitations << '\n';
    cout << "QUESTIONS " << questions << '\n';
    cout << "CONTOURNEMENTS " << detours << '\n';
    cout << "NON_ESSAYES " << notTried << '\n';
    cout << "ABANDONS " << abandons << '\n';
    cout << "ANNULATIONS " << cancellations << '\n';

    cout << "PREMIERE_ANNULATION "
         << firstCancellation << '\n';

    cout << "LE_PLUS_GRAVE";

    if (serious.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& name : serious)
            cout << " " << name;
    }
    cout << '\n';

    cout << "JOUR_MEME";

    if (sameDay.empty()) {
        cout << " AUCUN";
    } else {
        for (const Fix& fix : sameDay)
            cout << " " << fix.name;
    }
    cout << '\n';

    cout << "ENSUITE";

    if (later.empty()) {
        cout << " AUCUN";
    } else {
        for (const Fix& fix : later)
            cout << " " << fix.name;
    }
    cout << '\n';

    return 0;
}
