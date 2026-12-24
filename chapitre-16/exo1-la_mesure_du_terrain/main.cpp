
#include <bits/stdc++.h>
using namespace std;

struct File {
    string name;
    string place;
    long long lines;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<File> files(n);
    map<string, int> indexOf;
    map<string, long long> placeTotals;
    vector<string> places;

    long long total = 0;

    for (int i = 0; i < n; i++) {
        cin >> files[i].name
            >> files[i].place
            >> files[i].lines;

        indexOf[files[i].name] = i;

        if (placeTotals.find(files[i].place) == placeTotals.end()) {
            places.push_back(files[i].place);
            placeTotals[files[i].place] = 0;
        }

        placeTotals[files[i].place] += files[i].lines;
        total += files[i].lines;
    }

    int m;
    cin >> m;

    vector<vector<int>> graph(n);
    vector<int> indegree(n, 0);

    for (int i = 0; i < m; i++) {
        string a, b;
        cin >> a >> b;

        int u = indexOf[a];
        int v = indexOf[b];

        graph[u].push_back(v);
        indegree[v]++;
    }

    vector<int> entries;

    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0) {
            entries.push_back(i);
        }
    }

    long long entryTotal = 0;
    long long largest = -1;
    int bestEntry = -1;

    for (int entry : entries) {
        entryTotal += files[entry].lines;

        vector<bool> visited(n, false);
        stack<int> st;

        st.push(entry);
        visited[entry] = true;

        long long sum = 0;

        while (!st.empty()) {
            int u = st.top();
            st.pop();

            sum += files[u].lines;

            for (int v : graph[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    st.push(v);
                }
            }
        }

        cout << files[entry].name
             << " SEUL " << files[entry].lines
             << " AVEC " << sum << '\n';

        if (sum > largest) {
            largest = sum;
            bestEntry = entry;
        }
    }

    for (const string& place : places) {
        cout << "LIEU " << place
             << " " << placeTotals[place] << '\n';
    }

    cout << "TOTAL " << total << '\n';
    cout << "ENTREES " << entryTotal << '\n';
    cout << "CACHEES " << total - entryTotal << '\n';

    if (bestEntry == -1) {
        cout << "COMMENCER_PAR AUCUN\n";
    } else {
        cout << "COMMENCER_PAR "
             << files[bestEntry].name << '\n';
    }

    long long part = 0;

    if (bestEntry != -1 && total > 0) {
        part = (long long)(
            (__int128)100 * largest / total
        );
    }

    cout << "PART " << part << '\n';

    return 0;
}
