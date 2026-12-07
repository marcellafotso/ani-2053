#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

struct Ligne
{
int numero;
string auteur;
vector<int> dependances;
string texte;
bool gardee = true;
};

int main()
{
string mot;
int r;

cin >> mot >> r;

vector<int> defaut(r);

for (int i = 0; i < r; ++i)
{
    cin >> defaut[i];
}

int n;
cin >> n;

string ligne;
getline(cin, ligne);

vector<Ligne> lignes(n + 1);

for (int i = 0; i < n; ++i)
{
    getline(cin, ligne);
    istringstream flux(ligne);

    int k, d;
    Ligne actuelle;

    flux >> k >> actuelle.auteur >> d;

    actuelle.numero = k;

    for (int j = 0; j < d; ++j)
    {
        int dep;
        flux >> dep;
        actuelle.dependances.push_back(dep);
    }

    getline(flux, actuelle.texte);

    if (!actuelle.texte.empty() && actuelle.texte[0] == ' ')
    {
        actuelle.texte.erase(0, 1);
    }

    lignes[k] = actuelle;
}

int essais = 0;
int refus = 0;
vector<int> decisives;

for (int k = n; k >= 1; --k)
{
    ++essais;
    lignes[k].gardee = false;

    bool compile = true;

    for (int i = 1; i <= n; ++i)
    {
        if (lignes[i].gardee)
        {
            for (int dep : lignes[i].dependances)
            {
                if (!lignes[dep].gardee)
                {
                    compile = false;
                    break;
                }
            }
        }

        if (!compile)
            break;
    }

    if (!compile)
    {
        lignes[k].gardee = true;
        ++refus;
        continue;
    }

    bool defautPresent = true;

    for (int numero : defaut)
    {
        if (!lignes[numero].gardee)
        {
            defautPresent = false;
            break;
        }
    }

    if (!defautPresent)
    {
        lignes[k].gardee = true;
        decisives.push_back(k);
    }
}

int gardees = 0;

for (int k = 1; k <= n; ++k)
{
    if (lignes[k].gardee)
    {
        ++gardees;
        cout << k << " " << lignes[k].texte << '\n';
    }
}

sort(decisives.begin(), decisives.end());

cout << "LIGNES " << gardees << '\n';
cout << "ESSAIS " << essais << '\n';
cout << "REFUS " << refus << '\n';

cout << "DECISIVES";
for (int k : decisives)
{
    cout << " " << k;
}
cout << '\n';

int plusPetite = -1;

for (int k : decisives)
{
    if (lignes[k].auteur == "APP")
    {
        if (plusPetite == -1 || k < plusPetite)
        {
            plusPetite = k;
        }
    }
}

if (plusPetite != -1)
{
    cout << "VERDICT REGARDEZ_LIGNE " << plusPetite << '\n';
}
else
{
    cout << "VERDICT TEMOIN_A_ENVOYER\n";
}

return 0;
}