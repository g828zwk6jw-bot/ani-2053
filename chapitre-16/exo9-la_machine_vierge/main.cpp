
#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <sstream>
using namespace std;

struct Need {
    string name;
    string moment;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Need> needs;
    unordered_set<string> delivered;
    vector<string> actions;

    string line;

    while (getline(cin, line)) {
        if (line.empty()) continue;

        istringstream in(line);
        string command;
        in >> command;

        if (command == "BESOIN") {
            Need need;
            in >> need.name >> need.moment;
            needs.push_back(need);
        }
        else if (command == "LIVRE") {
            string name;
            in >> name;
            delivered.insert(name);
        }
        else if (command == "SEANCE") {
            string action;
            while (in >> action)
                actions.push_back(action);
        }
    }

    unordered_set<string> available = delivered;

    vector<string> moments;
    moments.push_back("LANCEMENT");

    for (const string& action : actions)
        moments.push_back(action);

    int attempts = 0;
    int added = 0;

    while (true) {
        ++attempts;

        bool foundMissing = false;

        for (const string& moment : moments) {
            for (const Need& need : needs) {
                if (need.moment == moment &&
                    !available.count(need.name)) {

                    cout << "ESSAI " << attempts << " "
                         << moment << " MANQUE "
                         << need.name << '\n';

                    available.insert(need.name);
                    ++added;
                    foundMissing = true;
                    break;
                }
            }

            if (foundMissing)
                break;
        }

        if (!foundMissing) {
            cout << "ESSAI " << attempts << " OK\n";
            break;
        }
    }

    // Find risks: needs never checked during the session.
    unordered_set<string> visitedMoments;
    visitedMoments.insert("LANCEMENT");

    for (const string& action : actions)
        visitedMoments.insert(action);

    vector<string> risks;
    unordered_set<string> riskNames;

    for (const Need& need : needs) {
        if (visitedMoments.count(need.moment) == 0 &&
            !delivered.count(need.name) &&
            !riskNames.count(need.name)) {

            risks.push_back(need.name);
            riskNames.insert(need.name);
        }
    }

    cout << "ESSAIS " << attempts << '\n';
    cout << "AJOUTES " << added << '\n';

    cout << "RISQUES";
    if (risks.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& name : risks)
            cout << " " << name;
    }

    cout << '\n';

    return 0;
}
