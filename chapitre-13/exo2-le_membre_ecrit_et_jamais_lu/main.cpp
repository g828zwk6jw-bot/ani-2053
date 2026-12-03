
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct Member {
    bool declared = false;
    bool written = false;
    bool read = false;
    string firstWrite;
};

int main() {
    unordered_map<string, Member> members;
    unordered_map<string, vector<string>> getters;
    unordered_set<string> calledGetters;

    vector<string> declarationOrder;

    string line;
    int ignores = 0;

    while (getline(cin, line)) {
        if (line.empty()) {
            continue;
        }

        istringstream input(line);

        string place, kind;
        input >> place >> kind;

        if (kind == "COMMENTE") {
            ignores++;
            continue;
        }

        if (kind == "DECL") {
            string member;
            input >> member;

            if (!members[member].declared) {
                members[member].declared = true;
                declarationOrder.push_back(member);
            }
        }
        else if (kind == "ECRIT") {
            string member;
            input >> member;

            Member& m = members[member];

            if (!m.written) {
                m.written = true;
                m.firstWrite = place;
            }
        }
        else if (kind == "LU") {
            string member;
            input >> member;

            members[member].read = true;
        }
        else if (kind == "GETTER") {
            string getter, member;
            input >> getter >> member;

            getters[getter].push_back(member);
        }
        else if (kind == "APPEL") {
            string getter;
            input >> getter;

            calledGetters.insert(getter);
        }
    }

    int morts = 0;

    for (const string& name : declarationOrder) {
        Member& member = members[name];

        if (!member.written) {
            cout << name << " JAMAIS_ECRIT\n";
            continue;
        }

        bool vivant = member.read;

        for (const auto& getter : getters) {
            if (calledGetters.count(getter.first)) {
                for (const string& associatedMember : getter.second) {
                    if (associatedMember == name) {
                        vivant = true;
                    }
                }
            }
        }

        if (vivant) {
            cout << name << " VIVANT\n";
        }
        else {
            cout << name << " MORT "
                 << member.firstWrite << "\n";
            morts++;
        }
    }

    cout << "MORTS " << morts << "\n";
    cout << "IGNORES " << ignores << "\n";

    return 0;
}
