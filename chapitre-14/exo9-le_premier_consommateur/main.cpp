#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <sstream>

using namespace std;

struct Calcul {
string nom;
int nombre = 0;
};

int main() {
vector<Calcul> calculs;
map<string, int> positions;
set<string> offres;

int appels = 0;
string ligne;

// Lire toute l'entrée avant de classer les calculs
while (getline(cin, ligne)) {
    if (ligne.empty()) {
        continue;
    }

    istringstream flux(ligne);

    string premier, deuxieme, troisieme;
    flux >> premier;

    if (premier == "OFFRE") {
        flux >> deuxieme;
        offres.insert(deuxieme);
    }
    else {
        flux >> deuxieme >> troisieme;

        if (deuxieme == "APPELLE") {
            appels++;
        }
        else if (deuxieme == "CALCULE") {
            if (positions.find(troisieme) == positions.end()) {
                positions[troisieme] = calculs.size();

                Calcul nouveau;
                nouveau.nom = troisieme;
                nouveau.nombre = 0;

                calculs.push_back(nouveau);
            }

            calculs[positions[troisieme]].nombre++;
        }
    }
}

int manques = 0;
int doublons = 0;

string premierManque = "AUCUN";
int maximum = 0;

// Classer les calculs dans l'ordre de première apparition
for (const Calcul& c : calculs) {
    if (offres.find(c.nom) != offres.end()) {
        cout << c.nom << " DOUBLON " << c.nombre << '\n';
        doublons++;
    }
    else {
        cout << c.nom << " MANQUE " << c.nombre << '\n';
        manques++;

        // En cas d'égalité, conserver le premier rencontré
        if (c.nombre > maximum) {
            maximum = c.nombre;
            premierManque = c.nom;
        }
    }
}

cout << "APPELS " << appels << '\n';
cout << "MANQUES " << manques << '\n';
cout << "DOUBLONS " << doublons << '\n';
cout << "PREMIER_MANQUE " << premierManque << '\n';

return 0;
}