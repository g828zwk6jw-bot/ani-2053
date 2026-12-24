
#include <bits/stdc++.h>
using namespace std;

struct Instruction {
    string type;
    string a, b;
    int layer = 0;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    map<string, int> components;
    vector<Instruction> instructions;

    string command;

    int couche1 = 0, couche2 = 0, couche3 = 0;
    int montees = 0, gardeFou = 0, inconnus = 0;

    vector<string> review;
    set<string> reviewed;

    while (cin >> command) {
        if (command == "COMPOSANT") {
            string name;
            int layer;
            cin >> name >> layer;

            components[name] = layer;

            if (layer == 1) couche1++;
            else if (layer == 2) couche2++;
            else if (layer == 3) couche3++;

        } else if (command == "UTILISE") {
            string a, b;
            cin >> a >> b;

            instructions.push_back({"UTILISE", a, b});

        } else if (command == "TESTE") {
            string a, mot;
            cin >> a >> mot;

            instructions.push_back({"TESTE", a, mot});
        }
    }

    for (const auto& ins : instructions) {
        if (ins.type == "UTILISE") {
            cout << "UTILISE " << ins.a << " " << ins.b << " ";

            if (!components.count(ins.a) ||
                !components.count(ins.b)) {
                cout << "INCONNU\n";
                inconnus++;
            } else if (components[ins.a] < components[ins.b]) {
                cout << "MONTEE\n";
                montees++;

                if (reviewed.insert(ins.a).second)
                    review.push_back(ins.a);

            } else {
                cout << "OK\n";
            }

        } else {
            cout << "TESTE " << ins.a << " " << ins.b << " ";

            if (!components.count(ins.a)) {
                cout << "INCONNU\n";
                inconnus++;
            } else if (components[ins.a] == 1 ||
                       components[ins.a] == 2) {
                cout << "GARDE_FOU\n";
                gardeFou++;

                if (reviewed.insert(ins.a).second)
                    review.push_back(ins.a);

            } else {
                cout << "OK\n";
            }
        }
    }

    cout << "COUCHE1 " << couche1 << '\n';
    cout << "COUCHE2 " << couche2 << '\n';
    cout << "COUCHE3 " << couche3 << '\n';
    cout << "MONTEES " << montees << '\n';
    cout << "GARDE_FOU " << gardeFou << '\n';
    cout << "INCONNUS " << inconnus << '\n';

    cout << "A_REVOIR";

    if (review.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& name : review)
            cout << " " << name;
    }

    cout << '\n';

    return 0;
}
