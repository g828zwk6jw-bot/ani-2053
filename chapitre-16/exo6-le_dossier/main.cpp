
#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
using namespace std;

struct File {
    string path;
    int lines;
};

bool endsWith(const string& s, const string& suffix) {
    if (s.size() < suffix.size()) return false;
    return s.compare(s.size() - suffix.size(),
                     suffix.size(), suffix) == 0;
}

bool containsDebug(const string& s) {
    string lower = s;
    transform(lower.begin(), lower.end(), lower.begin(),
              [](unsigned char c) { return (char)tolower(c); });
    return lower.find("debug") != string::npos;
}

bool hasSrcFolder(const string& path) {
    size_t start = 0;

    while (start < path.size()) {
        size_t end = path.find('/', start);
        if (end == string::npos) end = path.size();

        if (path.substr(start, end - start) == "src")
            return true;

        start = end + 1;
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<File> files;
    unordered_set<string> existing;

    for (int i = 0; i < n; ++i) {
        File f;
        cin >> f.path >> f.lines;
        files.push_back(f);
        existing.insert(f.path);
    }

    int m;
    cin >> m;

    vector<string> needs;
    vector<string> missing;

    for (int i = 0; i < m; ++i) {
        string path;
        cin >> path;
        needs.push_back(path);

        if (!existing.count(path))
            missing.push_back(path);
    }

    // Programme
    string program = "";
    for (const File& f : files) {
        if (f.path.find('/') == string::npos &&
            endsWith(f.path, ".exe")) {
            program = f.path;
            break;
        }
    }

    bool programOK = false;

    if (program.empty()) {
        cout << "PROGRAMME MANQUE\n";
    } else if (program == "a.exe" || containsDebug(program)) {
        cout << "PROGRAMME DOUTEUX " << program << '\n';
    } else {
        cout << "PROGRAMME OK " << program << '\n';
        programOK = true;
    }

    // Besoins
    if (missing.empty()) {
        cout << "BESOINS OK\n";
    } else {
        cout << "BESOINS MANQUE";
        for (const string& path : missing)
            cout << " " << path;
        cout << '\n';
    }

    // Exemple
    bool exampleOK = false;

    for (const File& f : files) {
        if (f.path.rfind("exemples/", 0) == 0 &&
            f.path.size() > string("exemples/").size()) {
            exampleOK = true;
            break;
        }
    }

    cout << "EXEMPLE "
         << (exampleOK ? "OK" : "MANQUE") << '\n';

    // Guide
    bool guideFound = false;
    int guideLines = 0;

    for (const File& f : files) {
        if (f.path == "LISEZMOI.txt") {
            guideFound = true;
            guideLines = f.lines;
            break;
        }
    }

    if (!guideFound || guideLines == 0) {
        cout << "MODE_D_EMPLOI MANQUE\n";
    } else if (guideLines > 11) {
        cout << "MODE_D_EMPLOI TROP_LONG\n";
    } else {
        cout << "MODE_D_EMPLOI OK\n";
    }

    // MANQUES.txt
    bool gapsOK = false;

    for (const File& f : files) {
        if (f.path == "MANQUES.txt" && f.lines >= 1) {
            gapsOK = true;
            break;
        }
    }

    cout << "MANQUES "
         << (gapsOK ? "OK" : "MANQUE") << '\n';

    // CONTACT.txt
    bool contactOK = false;

    for (const File& f : files) {
        if (f.path == "CONTACT.txt" && f.lines >= 1) {
            contactOK = true;
            break;
        }
    }

    cout << "CONTACT "
         << (contactOK ? "OK" : "MANQUE") << '\n';

    // Sources
    vector<string> sources;

    for (const File& f : files) {
        if (endsWith(f.path, ".cpp") ||
            endsWith(f.path, ".h") ||
            endsWith(f.path, ".hpp") ||
            endsWith(f.path, ".inl") ||
            hasSrcFolder(f.path)) {
            sources.push_back(f.path);
        }
    }

    cout << "SOURCES " << sources.size() << '\n';

    cout << "A_RETIRER";
    if (sources.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& path : sources)
            cout << " " << path;
    }
    cout << '\n';

    // Verdict
    bool deliverable =
        programOK &&
        missing.empty() &&
        exampleOK &&
        guideFound &&
        guideLines >= 1 &&
        guideLines <= 11 &&
        gapsOK &&
        contactOK &&
        sources.empty();

    cout << "VERDICT "
         << (deliverable ? "LIVRABLE" : "A_REPRENDRE")
         << '\n';

    return 0;
}
