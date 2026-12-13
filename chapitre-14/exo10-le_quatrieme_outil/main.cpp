#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

int main() {
map<string, int> durees;

durees["MESURE"] = 0;
durees["CARTE"] = 0;
durees["LISTE"] = 0;
durees["PROPOSITION"] = 0;
durees["SOURCE"] = 0;

vector<string> ordre;
vector<string> etapes = {
    "MESURE", "CARTE", "LISTE", "PROPOSITION"
};

map<string, bool> dejaVu;
for (const string& etape : etapes) {
    dejaVu[etape] = false;
}

int sourceAvantCarte = 0;
int premiereCarte = -1;

int minutePrecedente = -1;
string actionPrecedente;

int premiereMinute = 0;
int minuteFin = 0;
bool premiereLigne = true;

int minute;
string action;

while (cin >> minute >> action) {
    if (premiereLigne) {
        premiereMinute = minute;
        premiereLigne = false;
    }

    if (action == "FIN") {
        minuteFin = minute;
        break;
    }

    // Calculer la durée de l'action précédente
    if (minutePrecedente != -1) {
        int duree = minute - minutePrecedente;

        durees[actionPrecedente] += duree;

        if (actionPrecedente == "SOURCE" &&
            (premiereCarte == -1 ||
             minutePrecedente < premiereCarte)) {
            sourceAvantCarte += duree;
        }
    }

    // Enregistrer la première apparition des quatre étapes
    for (const string& etape : etapes) {
        if (action == etape && !dejaVu[etape]) {
            dejaVu[etape] = true;
            ordre.push_back(etape);
        }
    }

    if (action == "CARTE" && premiereCarte == -1) {
        premiereCarte = minute;
    }

    minutePrecedente = minute;
    actionPrecedente = action;
}

int livrables = 0;
for (const string& etape : etapes) {
    if (dejaVu[etape]) {
        livrables++;
    }
}

int temps = minuteFin - premiereMinute;

// Déterminer le verdict
string verdict;

if (livrables < 4) {
    verdict = "INCOMPLET";
}
else {
    bool ordreCorrect = true;

    for (int i = 0; i < 4; i++) {
        if (ordre[i] != etapes[i]) {
            ordreCorrect = false;
            break;
        }
    }

    if (!ordreCorrect) {
        verdict = "DESORDRE";
    }
    else if (sourceAvantCarte > 0) {
        verdict = "SOURCE_TROP_TOT";
    }
    else if (temps > 120) {
        verdict = "HORS_TEMPS";
    }
    else {
        verdict = "METHODE_TENUE";
    }
}

cout << "MESURE " << durees["MESURE"] << '\n';
cout << "CARTE " << durees["CARTE"] << '\n';
cout << "LISTE " << durees["LISTE"] << '\n';
cout << "PROPOSITION " << durees["PROPOSITION"] << '\n';
cout << "SOURCE " << durees["SOURCE"] << '\n';
cout << "SOURCE_AVANT_CARTE " << sourceAvantCarte << '\n';
cout << "LIVRABLES " << livrables << '\n';
cout << "TEMPS " << temps << '\n';
cout << "VERDICT " << verdict << '\n';

return 0;
}