#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
int n;
cin >> n;

vector<string> maintenant;
vector<string> decouper;
vector<string> enPassant;
vector<string> jamais;

int offerts = 0;
int manques = 0;
int dettes = 0;
int ecartes = 0;

for (int i = 0; i < n; i++) {
    string type;
    cin >> type;

    if (type == "QUESTION") {
        string nom, reponse, valeur, cout;
        cin >> nom >> reponse >> valeur >> cout;

        if (reponse == "OUI") {
            offerts++;
        } else if (reponse == "NON") {
            manques++;

            if (valeur == "FORTE" && cout == "FAIBLE") {
                maintenant.push_back(nom);
            } else if (valeur == "FORTE" && cout == "ELEVE") {
                decouper.push_back(nom);
            } else if (valeur == "FAIBLE" && cout == "FAIBLE") {
                enPassant.push_back(nom);
            } else if (valeur == "FAIBLE" && cout == "ELEVE") {
                jamais.push_back(nom);
            }
        }
    } else if (type == "DETTE") {
        string nom;
        cin >> nom;
        dettes++;
    } else if (type == "REECRITURE" ||
               type == "ENVIE" ||
               type == "CHOIX") {
        string nom;
        cin >> nom;
        ecartes++;
    }
}

// Afficher les manques dans l'ordre demandé
for (const string& nom : maintenant) {
    cout << nom << " MAINTENANT\n";
}

for (const string& nom : decouper) {
    cout << nom << " DECOUPER\n";
}

for (const string& nom : enPassant) {
    cout << nom << " EN_PASSANT\n";
}

for (const string& nom : jamais) {
    cout << nom << " JAMAIS\n";
}

// Totaux
cout << "OFFERTS " << offerts << '\n';
cout << "MANQUES " << manques << '\n';
cout << "DETTES " << dettes << '\n';
cout << "ECARTES " << ecartes << '\n';

// Décision sur la liste
if (manques == 0) {
    cout << "LISTE VIDE\n";
} else if (manques >= 3 && jamais.empty()) {
    cout << "LISTE SANS_REFUS\n";
} else {
    cout << "LISTE DECIDEE\n";
}

return 0;
}