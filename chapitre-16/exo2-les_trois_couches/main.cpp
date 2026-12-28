#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
using namespace std;

struct Ligne {
string contenu;
string type;
string a;
string b;
};

int main() {
string ligne;

unordered_map<string, int> composants;
vector<Ligne> lignes;

int couche1 = 0;
int couche2 = 0;
int couche3 = 0;

// Première lecture : déclarations et opérations
while (getline(cin, ligne)) {
    if (ligne.empty()) continue;

    istringstream flux(ligne);
    string type;
    flux >> type;

    if (type == "COMPOSANT") {
        string nom;
        int couche;
        flux >> nom >> couche;

        composants[nom] = couche;

        if (couche == 1) couche1++;
        else if (couche == 2) couche2++;
        else if (couche == 3) couche3++;
    }
    else if (type == "UTILISE") {
        string a, b;
        flux >> a >> b;

        lignes.push_back({ligne, type, a, b});
    }
    else if (type == "TESTE") {
        string a, mot;
        flux >> a >> mot;

        lignes.push_back({ligne, type, a, mot});
    }
}

int montees = 0;
int gardeFou = 0;
int inconnus = 0;

vector<string> aRevoir;
unordered_set<string> dejaVus;

// Deuxième lecture : vérification des règles
for (const Ligne& l : lignes) {
    string verdict;

    if (l.type == "UTILISE") {
        if (composants.find(l.a) == composants.end() ||
            composants.find(l.b) == composants.end()) {
            verdict = "INCONNU";
            inconnus++;
        }
        else if (composants[l.a] < composants[l.b]) {
            verdict = "MONTEE";
            montees++;

            if (dejaVus.insert(l.a).second) {
                aRevoir.push_back(l.a);
            }
        }
        else {
            verdict = "OK";
        }
    }
    else {
        if (composants.find(l.a) == composants.end()) {
            verdict = "INCONNU";
            inconnus++;
        }
        else if (composants[l.a] == 1 ||
                 composants[l.a] == 2) {
            verdict = "GARDE_FOU";
            gardeFou++;

            if (dejaVus.insert(l.a).second) {
                aRevoir.push_back(l.a);
            }
        }
        else {
            verdict = "OK";
        }
    }

    cout << l.contenu << " " << verdict << '\n';
}

// Résultats finaux
cout << "COUCHE1 " << couche1 << '\n';
cout << "COUCHE2 " << couche2 << '\n';
cout << "COUCHE3 " << couche3 << '\n';
cout << "MONTEES " << montees << '\n';
cout << "GARDE_FOU " << gardeFou << '\n';
cout << "INCONNUS " << inconnus << '\n';

cout << "A_REVOIR";

if (aRevoir.empty()) {
    cout << " AUCUN";
}
else {
    for (const string& nom : aRevoir) {
        cout << " " << nom;
    }
}

cout << '\n';

return 0;
}