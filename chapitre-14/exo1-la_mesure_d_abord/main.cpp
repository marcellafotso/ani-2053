#include <iostream>
#include <string>
#include <set>
#include <cmath>

using namespace std;

int main() {
int n;
cin >> n;

int fichiers = 0;
long long regles = 0;
long long glue = 0;

set<string> dossiers;

for (int i = 0; i < n; i++) {
    string chemin, genre;
    long long lignes;

    cin >> chemin >> lignes >> genre;

    if (genre == "PROJET") {
        continue;
    }

    fichiers++;

    if (genre == "REGLES") {
        regles += lignes;
    } else if (genre == "GLUE") {
        glue += lignes;
    }

    size_t position = chemin.find_last_of('/');

    string dossier = (position == string::npos)
                     ? "."
                     : chemin.substr(0, position);

    dossiers.insert(dossier);
}

long long total = regles + glue;

cout << "FICHIERS " << fichiers << '\n';
cout << "LIGNES " << total << '\n';
cout << "REGLES " << regles << '\n';
cout << "GLUE " << glue << '\n';

string rapport;

if (regles == 0 && glue == 0) {
    rapport = "AUCUN";
} else if (regles == 0) {
    rapport = "SANS_REGLES";
} else if (glue == 0) {
    rapport = "SANS_GLUE";
} else if (glue >= regles) {
    long long ratio = static_cast<long long>(
        floor(static_cast<double>(glue) / regles + 0.5)
    );
    rapport = "1:" + to_string(ratio);
} else {
    long long ratio = static_cast<long long>(
        floor(static_cast<double>(regles) / glue + 0.5)
    );
    rapport = to_string(ratio) + ":1";
}

cout << "RAPPORT " << rapport << '\n';
cout << "DOSSIERS " << dossiers.size() << '\n';

string lecture;

if (fichiers == 0) {
    lecture = "AUCUNE";
} else if (dossiers.size() >= 2) {
    lecture = "PAR_DOSSIERS";
} else {
    lecture = "BOUT_EN_BOUT";
}

cout << "LECTURE " << lecture << '\n';

return 0;
}