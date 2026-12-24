
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
using namespace std;

struct Socket {
    string name;
    string type;
};

struct Node {
    string name;
    vector<Socket> inputs;
    vector<Socket> outputs;
};

struct Link {
    int from;
    int to;
    string outputName;
    string inputName;
    bool faulty;
};

int findNode(const vector<Node>& nodes, const string& name) {
    for (int i = 0; i < (int)nodes.size(); ++i)
        if (nodes[i].name == name) return i;
    return -1;
}

int findSocket(const vector<Socket>& sockets, const string& name) {
    for (int i = 0; i < (int)sockets.size(); ++i)
        if (sockets[i].name == name) return i;
    return -1;
}

bool hasPath(int start, int target, const vector<Link>& links,
             int nodeCount) {
    vector<bool> visited(nodeCount, false);
    vector<int> pending(1, start);
    visited[start] = true;

    while (!pending.empty()) {
        int current = pending.back();
        pending.pop_back();

        if (current == target) return true;

        for (const Link& link : links) {
            if (link.from == current && !visited[link.to]) {
                visited[link.to] = true;
                pending.push_back(link.to);
            }
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string policy;
    if (!(cin >> policy)) return 0;

    vector<Node> nodes;
    vector<pair<string, string>> conversions;
    vector<Link> links;

    string line;
    getline(cin, line);

    while (getline(cin, line)) {
        if (line.empty()) continue;

        istringstream in(line);
        string command;
        in >> command;

        if (command == "NOEUD") {
            string name;
            in >> name;
            nodes.push_back({name, {}, {}});
        }
        else if (command == "ENTREE") {
            string nodeName, socketName, type;
            in >> nodeName >> socketName >> type;
            int n = findNode(nodes, nodeName);
            if (n != -1)
                nodes[n].inputs.push_back({socketName, type});
        }
        else if (command == "SORTIE") {
            string nodeName, socketName, type;
            in >> nodeName >> socketName >> type;
            int n = findNode(nodes, nodeName);
            if (n != -1)
                nodes[n].outputs.push_back({socketName, type});
        }
        else if (command == "CONVERSION") {
            string from, to;
            in >> from >> to;
            conversions.push_back({from, to});
        }
        else if (command == "LIER") {
            string a, outputName, b, inputName;
            in >> a >> outputName >> b >> inputName;

            cout << "LIER " << a << " " << outputName << " "
                 << b << " " << inputName << " ";

            int na = findNode(nodes, a);
            int nb = findNode(nodes, b);

            if (na == -1 || nb == -1) {
                cout << "REFUSE NOEUD_INCONNU\n";
                continue;
            }

            if (na == nb) {
                cout << "REFUSE MEME_NOEUD\n";
                continue;
            }

            int outIndex = findSocket(nodes[na].outputs, outputName);
            int inIndex = findSocket(nodes[nb].inputs, inputName);

            int wrongOut = findSocket(nodes[na].inputs, outputName);
            int wrongIn = findSocket(nodes[nb].outputs, inputName);

            if (outIndex == -1 || inIndex == -1) {
                if (wrongOut != -1 || wrongIn != -1)
                    cout << "REFUSE SENS\n";
                else
                    cout << "REFUSE PRISE_INCONNUE\n";
                continue;
            }

            string outputType = nodes[na].outputs[outIndex].type;
            string inputType = nodes[nb].inputs[inIndex].type;

            bool compatible = (outputType == inputType);

            for (const auto& conversion : conversions) {
                if (conversion.first == outputType &&
                    conversion.second == inputType) {
                    compatible = true;
                    break;
                }
            }

            bool faulty = !compatible;

            if (faulty && policy == "EMPECHER") {
                cout << "REFUSE TYPE\n";
                continue;
            }

            if (hasPath(nb, na, links, (int)nodes.size())) {
                cout << "REFUSE BOUCLE\n";
                continue;
            }

            bool replaced = false;

            for (int i = 0; i < (int)links.size(); ++i) {
                if (links[i].to == nb &&
                    links[i].inputName == inputName) {
                    links.erase(links.begin() + i);
                    replaced = true;
                    break;
                }
            }

            links.push_back({na, nb, outputName, inputName, faulty});

            if (faulty && policy == "SIGNALER")
                cout << "ROUGE";
            else
                cout << "ACCEPTE";

            if (replaced) cout << " REMPLACE";
            cout << '\n';
        }
    }

    int faultyCount = 0;
    for (const Link& link : links)
        if (link.faulty) ++faultyCount;

    int signaled = (policy == "SIGNALER") ? faultyCount : 0;

    cout << "LIENS " << links.size() << '\n';
    cout << "FAUTIFS " << faultyCount << '\n';
    cout << "SIGNALES " << signaled << '\n';

    vector<bool> written(nodes.size(), false);
    vector<int> order;

    while (order.size() < nodes.size()) {
        bool progress = false;

        for (int i = 0; i < (int)nodes.size(); ++i) {
            if (written[i]) continue;

            bool ready = true;
            for (const Link& link : links) {
                if (link.to == i && !written[link.from]) {
                    ready = false;
                    break;
                }
            }

            if (ready) {
                written[i] = true;
                order.push_back(i);
                progress = true;
            }
        }

        if (!progress) break;
    }

    cout << "ORDRE";
    if (nodes.empty()) {
        cout << " AUCUN";
    } else {
        for (int n : order)
            cout << " " << nodes[n].name;
    }
    cout << '\n';

    cout << "EXECUTION "
         << (faultyCount > 0 ? "ECHEC" : "OK") << '\n';

    return 0;
}
