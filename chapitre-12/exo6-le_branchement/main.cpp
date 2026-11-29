
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Event {
    long long second;
    string action;
};

int main() {
    string mode;
    string currentPath;
    string documentPath;
    int interval;

    string word;

    cin >> word >> mode;
    cin >> word >> interval;
    cin >> word >> documentPath;

    vector<Event> events;

    Event event;

    while (cin >> event.second >> event.action) {
        events.push_back(event);

        if (event.action == "FIN") {
            break;
        }
    }

    int changes = 0;
    int documentChanges = 0;

    bool changed = false;
    bool star = false;

    int elapsed = 0;

    currentPath = documentPath;

    size_t index = 0;

    long long lastSecond = events.back().second;

    for (long long s = 0; s <= lastSecond; ++s) {

        bool finished = false;

        while (index < events.size() &&
               events[index].second == s) {

            string action = events[index].action;

            if (action == "FIN") {
                finished = true;
                break;
            }

            if (action == "CHANGE") {
                changes++;
                changed = true;
                star = true;
            }

            else if (action == "CTRL_S") {
                cout << s << " MANUEL "
                     << currentPath << " "
                     << changes << '\n';

                if (currentPath == documentPath) {
                    documentChanges = changes;
                }

                star = false;
                changed = false;
                elapsed = 0;
            }

            index++;
        }

        if (finished) {
            cout << "FIN " << s << '\n';
            break;
        }

        if (s >= 1) {
            elapsed++;

            if (changed && elapsed >= interval) {

                string backupPath = currentPath + ".auto";

                cout << s << " AUTO "
                     << backupPath << " "
                     << changes << '\n';

                if (backupPath == documentPath) {
                    documentChanges = changes;
                }

                changed = false;
                elapsed = 0;

                if (mode == "NAIF") {
                    currentPath = backupPath;
                    star = false;
                }
            }
        }
    }

    cout << "CHEMIN_COURANT "
         << currentPath << '\n';

    cout << "ETOILE "
         << (star ? "OUI" : "NON") << '\n';

    cout << "DOCUMENT "
         << documentChanges << " SUR "
         << changes << '\n';

    cout << "HORS_DOCUMENT "
         << changes - documentChanges << '\n';

    return 0;
}
