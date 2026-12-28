#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
using namespace std;

struct Fichier {
string chemin;
int lignes;
};

bool contientDebug(const string& nom) {
string copie = nom;

transform(copie.begin(), copie.end(), copie.begin(),
          [](unsigned char c) {
              return static_cast<char>(tolower(c));
          });

return copie.find("debug") != string::npos;
}

bool estSource(const string& chemin) {
size_t slash = chemin.find_last_of('/');
string nom = (slash == string::npos)
? chemin
: chemin.substr(slash + 1);

size_t point = nom.find_last_of('.');
string extension = (point == string::npos)
                   ? ""
                   : nom.substr(point);

if (extension == ".cpp" ||
    extension == ".h" ||
    extension == ".hpp" ||
    extension == ".inl") {
    return true;
}

size_t debut = 0;

while (debut < chemin.size()) {
    size_t fin = chemin.find('/', debut);

    string dossier = chemin.substr(
        debut,
        fin == string::npos ? string::npos : fin - debut
    );

    if (dossier == "src") {
        return true;
    }

    if (fin == string::npos) break;
    debut = fin + 1;
}

return false;
}

int main() {
int n;
cin >> n;

vector<Fichier> fichiers;
unordered_set<string> chemins;

for (int i = 0; i < n; i++) {
    Fichier f;
    cin >> f.chemin >> f.lignes;

    fichiers.push_back(f);
    chemins.insert(f.chemin);
}

int m;
cin >> m;

vector<string> besoins;
vector<string> absents;

for (int i = 0; i < m; i++) {
    string chemin;
    cin >> chemin;

    besoins.push_back(chemin);

    if (chemins.find(chemin) == chemins.end()) {
        absents.push_back(chemin);
    }
}

// Recherche du programme à la racine
string programme = "";
bool programmeTrouve = false;
bool programmeDouteux = false;

for (const Fichier& f : fichiers) {
    if (f.chemin.find('/') == string::npos &&
        f.chemin.size() >= 4 &&
        f.chemin.substr(f.chemin.size() - 4) == ".exe") {

        programme = f.chemin;
        programmeTrouve = true;

        programmeDouteux =
            (programme == "a.exe" || contientDebug(programme));

        break;
    }
}

if (!programmeTrouve) {
    cout << "PROGRAMME MANQUE\n";
}
else if (programmeDouteux) {
    cout << "PROGRAMME DOUTEUX " << programme << '\n';
}
else {
    cout << "PROGRAMME OK " << programme << '\n';
}

// Vérification des besoins
if (absents.empty()) {
    cout << "BESOINS OK\n";
}
else {
    cout << "BESOINS MANQUE";
    for (const string& chemin : absents) {
        cout << " " << chemin;
    }
    cout << '\n';
}

// Recherche des quatre éléments documentaires
bool exemple = false;
bool modePresent = false;
int lignesMode = 0;

bool manquesPresent = false;
bool contactPresent = false;

for (const Fichier& f : fichiers) {
    if (f.chemin.rfind("exemples/", 0) == 0 &&
        f.chemin.size() > 9) {
        exemple = true;
    }

    if (f.chemin == "LISEZMOI.txt") {
        modePresent = true;
        lignesMode = f.lignes;
    }

    if (f.chemin == "MANQUES.txt" && f.lignes >= 1) {
        manquesPresent = true;
    }

    if (f.chemin == "CONTACT.txt" && f.lignes >= 1) {
        contactPresent = true;
    }
}

cout << "EXEMPLE "
     << (exemple ? "OK" : "MANQUE") << '\n';

if (!modePresent || lignesMode == 0) {
    cout << "MODE_D_EMPLOI MANQUE\n";
}
else if (lignesMode > 11) {
    cout << "MODE_D_EMPLOI TROP_LONG\n";
}
else {
    cout << "MODE_D_EMPLOI OK\n";
}

cout << "MANQUES "
     << (manquesPresent ? "OK" : "MANQUE") << '\n';

cout << "CONTACT "
     << (contactPresent ? "OK" : "MANQUE") << '\n';

// Recherche des sources à retirer
vector<string> sources;

for (const Fichier& f : fichiers) {
    if (estSource(f.chemin)) {
        sources.push_back(f.chemin);
    }
}

cout << "SOURCES " << sources.size() << '\n';

cout << "A_RETIRER";

if (sources.empty()) {
    cout << " AUCUN";
}
else {
    for (const string& chemin : sources) {
        cout << " " << chemin;
    }
}

cout << '\n';

// Verdict final
bool programmeOK = programmeTrouve && !programmeDouteux;
bool besoinsOK = absents.empty();

bool modeOK = modePresent &&
              lignesMode >= 1 &&
              lignesMode <= 11;

bool livrable = programmeOK &&
                besoinsOK &&
                exemple &&
                modeOK &&
                manquesPresent &&
                contactPresent &&
                sources.empty();

cout << "VERDICT "
     << (livrable ? "LIVRABLE" : "A_REPRENDRE")
     << '\n';

return 0;
}