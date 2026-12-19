#include <iostream>
#include <string>
#include <map>
#include <set>
#include <vector>
using namespace std;

int main() {
int n;
cin >> n;

map<pair<string, string>, string> contrat;

for (int i = 0; i < n; i++) {
    string format, propriete, etat;
    cin >> format >> propriete >> etat;
    contrat[{format, propriete}] = etat;
}

int m;
cin >> m;

int portees = 0, definitives = 0;
int revisables = 0, muettes = 0;

set<string> dejaDocumentes;
vector<string> aDocumenter;

for (int i = 0; i < m; i++) {
    string format, propriete, verdict;
    cin >> format >> propriete;

    auto recherche = contrat.find({format, propriete});

    if (recherche == contrat.end()) {
        verdict = "MUET";
        muettes++;

        if (dejaDocumentes.insert(format).second)
            aDocumenter.push_back(format);
    }
    else if (recherche->second == "LU") {
        verdict = "PORTE";
        portees++;
    }
    else if (recherche->second == "FORMAT_NON") {
        verdict = "PERDU_DEFINITIF";
        definitives++;
    }
    else {
        verdict = "PERDU_REVISABLE";
        revisables++;
    }

    cout << format << " " << propriete
         << " " << verdict << '\n';
}

cout << "PORTEES " << portees << '\n';
cout << "DEFINITIVES " << definitives << '\n';
cout << "REVISABLES " << revisables << '\n';
cout << "MUETTES " << muettes << '\n';

cout << "A_DOCUMENTER";
if (aDocumenter.empty()) {
    cout << " AUCUN";
} else {
    for (const string& format : aDocumenter)
        cout << " " << format;
}

cout << '\n';
return 0;
}