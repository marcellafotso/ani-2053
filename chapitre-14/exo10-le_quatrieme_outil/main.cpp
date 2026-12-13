#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

int main() {
// Stocker les durees de chaque action
map<string, int> durees;

durees["MESURE"] = 0;
durees["CARTE"] = 0;
durees["LISTE"] = 0;
durees["PROPOSITION"] = 0;
durees["SOURCE"] = 0;

// Les quatre livrables attendus
vector<string> etapes = {
    "MESURE",
    "CARTE",
    "LISTE",
    "PROPOSITION"
};

// Memoriser les premieres apparitions
map<string, bool> dejaVu;

for (const string& etape : etapes) {
    dejaVu[etape] = false;
}

vector<string> ordre;

int sourceAvantCarte = 0;
int premiereCarte = -1;

int minutePrecedente = -1;
string actionPrecedente;

int premiereMinute = 0;
int minuteFin = 0;

bool premiereLigne = true;

int minute;
string action;

// Lire les actions
while (cin >> minute >> action) {

    if (premiereLigne) {
        premiereMinute = minute;
        premiereLigne = false;
    }

    // Calculer la duree de l'action precedente
    if (minutePrecedente != -1) {

        int duree = minute - minutePrecedente;

        durees[actionPrecedente] += duree;

        if (actionPrecedente == "SOURCE" &&
            (premiereCarte == -1 ||
             minutePrecedente < premiereCarte)) {

            sourceAvantCarte += duree;
        }
    }

    // FIN marque la fin de la seance
    if (action == "FIN") {
        minuteFin = minute;
        break;
    }

    // Enregistrer la premiere apparition de chaque livrable
    for (const string& etape : etapes) {

        if (action == etape && !dejaVu[etape]) {

            dejaVu[etape] = true;
            ordre.push_back(etape);
        }
    }

    // Memoriser la premiere CARTE
    if (action == "CARTE" && premiereCarte == -1) {
        premiereCarte = minute;
    }

    minutePrecedente = minute;
    actionPrecedente = action;
}

// Compter les livrables presents
int livrables = 0;

for (const string& etape : etapes) {

    if (dejaVu[etape]) {
        livrables++;
    }
}

// Calculer le temps total
int temps = minuteFin - premiereMinute;

// Determiner le verdict
string verdict;

if (livrables < 4) {

    verdict = "INCOMPLET";

} else {

    bool ordreCorrect = true;

    for (int i = 0; i < 4; i++) {

        if (ordre[i] != etapes[i]) {
            ordreCorrect = false;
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

// Afficher les resultats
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