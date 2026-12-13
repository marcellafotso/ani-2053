#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

using namespace std;

struct Piege {
string etiquette;
set<string> applications;
int commentaires = 0;

bool correctionExiste = false;
string endroitCorrection;
int appelantsCorrection = 0;
};

int main() {
int n;
cin >> n;

vector<Piege> pieges;
map<string, int> positions;

// Lecture des commentaires
for (int i = 0; i < n; i++) {
    string application, lieu, etiquette;
    cin >> application >> lieu >> etiquette;

    if (positions.find(etiquette) == positions.end()) {
        positions[etiquette] = pieges.size();

        Piege nouveau;
        nouveau.etiquette = etiquette;
        pieges.push_back(nouveau);
    }

    Piege& p = pieges[positions[etiquette]];

    p.applications.insert(application);
    p.commentaires++;
}

int m;
cin >> m;

// Lecture des corrections possibles
for (int i = 0; i < m; i++) {
    string etiquette, endroit;
    int appelants;

    cin >> etiquette >> endroit >> appelants;

    // Une correction n'est utile que pour un piège connu
    if (positions.find(etiquette) == positions.end()) {
        continue;
    }

    Piege& p = pieges[positions[etiquette]];

    // Les corrections des pièges locaux sont ignorées
    if (p.applications.size() < 2) {
        continue;
    }

    // Garder la correction la moins coûteuse.
    // En cas d'égalité, conserver la première.
    if (!p.correctionExiste ||
        appelants < p.appelantsCorrection) {

        p.correctionExiste = true;
        p.endroitCorrection = endroit;
        p.appelantsCorrection = appelants;
    }
}

int bibliotheque = 0;
int locaux = 0;
int commentairesEvites = 0;
int casseTotal = 0;

// Affichage des résultats dans l'ordre de première apparition
for (const Piege& p : pieges) {
    int k = p.applications.size();

    if (k >= 2) {
        bibliotheque++;
        commentairesEvites += p.commentaires;

        cout << p.etiquette << " BIBLIOTHEQUE " << k;

        if (p.correctionExiste) {
            cout << " CORRIGER " << p.endroitCorrection
                 << " CASSE " << p.appelantsCorrection;

            casseTotal += p.appelantsCorrection;
        } else {
            cout << " CORRIGER AUCUN";
        }

        cout << '\n';
    } else {
        locaux++;

        cout << p.etiquette << " LOCAL " << k << '\n';
    }
}

cout << "BIBLIOTHEQUE " << bibliotheque << '\n';
cout << "LOCAUX " << locaux << '\n';
cout << "COMMENTAIRES_EVITES " << commentairesEvites << '\n';
cout << "CASSE_TOTAL " << casseTotal << '\n';

return 0;
}