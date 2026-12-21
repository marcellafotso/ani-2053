#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

int main() {
string ligne;
unsigned long long binaires = 0, textes = 0, sommets = 0;

while (getline(cin, ligne)) {
    if (ligne.empty()) continue;

    istringstream flux(ligne);
    string type, nom;
    flux >> type;

    if (type == "FICHIER") {
        unsigned long long taille, n;
        flux >> nom >> taille >> n;

        if (taille >= 84 && (taille - 84) % 50 == 0
            && (taille - 84) / 50 == n) {
            unsigned long long s = 3ULL * n;
            cout << nom << " BINAIRE " << n
                 << " TRIANGLES " << s << " SOMMETS\n";
            binaires++;
            sommets += s;
        } else {
            cout << nom << " TEXTE\n";
            textes++;
        }
    }
    else if (type == "EXPORT") {
        unsigned long long t;
        flux >> nom >> t;
        cout << nom << " TAILLE " << 84ULL + 50ULL * t << '\n';
    }
    else if (type == "SOURCE") {
        vector<string> gardes, perdus;
        string propriete;

        while (flux >> propriete) {
            if (propriete == "POSITION" || propriete == "NORMALE")
                gardes.push_back(propriete);
            else
                perdus.push_back(propriete);
        }

        cout << "GARDE";
        for (const string& p : gardes) cout << " " << p;
        if (gardes.empty()) cout << " AUCUNE";
        cout << '\n';

        cout << "PERDU";
        for (const string& p : perdus) cout << " " << p;
        if (perdus.empty()) cout << " AUCUNE";
        cout << '\n';
    }
}

cout << "BINAIRES " << binaires << '\n';
cout << "TEXTES " << textes << '\n';
cout << "SOMMETS " << sommets << '\n';

return 0;
}