#include <iostream>
#include <string>
#include <map>
#include <algorithm>

using namespace std;

int main() {
map<string, int> dossiers;

int racine = 0;
int fichiers = 0;

string chemin;

// Lire les chemins jusqu'à la fin de l'entrée
while (getline(cin, chemin)) {
    if (chemin.empty()) {
        continue;
    }

    fichiers++;

    size_t position = chemin.find('/');

    if (position == string::npos) {
        // Le fichier est directement à la racine
        racine++;
    } else {
        // Seul le premier dossier est pris en compte
        string dossier = chemin.substr(0, position);
        dossiers[dossier]++;
    }
}

// Afficher les dossiers dans l'ordre alphabétique
for (const auto& element : dossiers) {
    cout << element.first << " " << element.second << '\n';
}

// Déterminer si un dossier a débordé
string deborde = "AUCUN";

if (dossiers.size() >= 2) {
    int maximum = 0;
    int nombre_maximum = 0;
    string candidat;

    for (const auto& element : dossiers) {
        if (element.second > maximum) {
            maximum = element.second;
            candidat = element.first;
            nombre_maximum = 1;
        } else if (element.second == maximum) {
            nombre_maximum++;
        }
    }

    // Il faut un seul dossier en tête et au moins 6 fichiers
    if (nombre_maximum == 1 && maximum >= 6) {
        bool condition = true;

        for (const auto& element : dossiers) {
            if (element.first != candidat &&
                maximum < 3 * element.second) {
                condition = false;
                break;
            }
        }

        if (condition) {
            deborde = candidat;
        }
    }
}

cout << "RACINE " << racine << '\n';
cout << "DOSSIERS " << dossiers.size() << '\n';
cout << "FICHIERS " << fichiers << '\n';
cout << "DEBORDE " << deborde << '\n';

return 0;
}