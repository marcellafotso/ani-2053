#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <sstream>

using namespace std;

int main() {
vector<string> membres;
set<string> membresVus;

vector<string> methodesPubliques;
set<string> methodesPubliquesVues;

set<string> appelants;
set<string> applications;

long long corpsEvites = 0;
bool appelMoteur = false;

string ligne;

while (getline(cin, ligne)) {
    if (ligne.empty()) {
        continue;
    }

    istringstream flux(ligne);
    string genre;
    flux >> genre;

    if (genre == "MEMBRE") {
        string nom;
        flux >> nom;

        if (membresVus.insert(nom).second) {
            membres.push_back(nom);
        }
    }
    else if (genre == "METHODE") {
        string nom, acces;
        flux >> nom >> acces;

        if (acces == "PUBLIQUE" &&
            methodesPubliquesVues.insert(nom).second) {
            methodesPubliques.push_back(nom);
        }
    }
    else if (genre == "CORPS") {
        string nom;
        long long lignes;
        flux >> nom >> lignes;

        corpsEvites += lignes;
    }
    else if (genre == "APPEL") {
        string chemin;
        flux >> chemin;

        if (appelants.insert(chemin).second) {
            if (chemin.rfind("Engine/", 0) == 0 ||
                chemin.rfind("Kernel/", 0) == 0) {
                appelMoteur = true;
            }
            else if (chemin.rfind("Applications/", 0) == 0) {
                size_t debut = string("Applications/").size();
                size_t fin = chemin.find('/', debut);

                if (fin != string::npos) {
                    applications.insert(
                        chemin.substr(debut, fin - debut)
                    );
                }
            }
        }
    }
}

cout << "POSSEDE " << membres.size();
for (const string& nom : membres) {
    cout << " " << nom;
}
cout << '\n';

cout << "APPELE_PAR ";

if (appelants.empty()) {
    cout << "PERSONNE";
}
else if (appelMoteur) {
    cout << "MOTEUR";
}
else if (applications.size() == 1) {
    cout << "UNE_APPLICATION " << *applications.begin();
}
else {
    cout << "APPLICATIONS " << applications.size();
}
cout << '\n';

cout << "APPELANTS " << appelants.size() << '\n';

cout << "PROMET " << methodesPubliques.size();
for (const string& nom : methodesPubliques) {
    cout << " " << nom;
}
cout << '\n';

cout << "CORPS_EVITES " << corpsEvites << '\n';

cout << "VERDICT "
     << (membres.size() <= 3 ? "SIMPLE" : "RICHE")
     << '\n';

return 0;
}