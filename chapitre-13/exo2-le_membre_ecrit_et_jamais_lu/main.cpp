#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>

using namespace std;

struct Membre
{
bool declare = false;
bool lu = false;
bool ecrit = false;
string premierLieu;
};

int main()
{
unordered_map<string, Membre> membres;
unordered_map<string, vector<string>> getters;
unordered_set<string> gettersAppeles;

vector<string> ordreDeclarations;

string ligne;
int ignores = 0;

while (getline(cin, ligne))
{
    if (ligne.empty())
    {
        continue;
    }

    istringstream flux(ligne);

    string lieu;
    string genre;

    flux >> lieu >> genre;

    if (genre == "COMMENTE")
    {
        ++ignores;
        continue;
    }

    if (genre == "DECL")
    {
        string nom;
        flux >> nom;

        if (!membres[nom].declare)
        {
            membres[nom].declare = true;
            ordreDeclarations.push_back(nom);
        }
    }
    else if (genre == "ECRIT")
    {
        string nom;
        flux >> nom;

        if (!membres[nom].ecrit)
        {
            membres[nom].ecrit = true;
            membres[nom].premierLieu = lieu;
        }
    }
    else if (genre == "LU")
    {
        string nom;
        flux >> nom;

        membres[nom].lu = true;
    }
    else if (genre == "GETTER")
    {
        string getter;
        string nom;

        flux >> getter >> nom;

        getters[getter].push_back(nom);
    }
    else if (genre == "APPEL")
    {
        string getter;
        flux >> getter;

        gettersAppeles.insert(getter);
    }
}

for (const string& getter : gettersAppeles)
{
    if (getters.find(getter) != getters.end())
    {
        for (const string& nom : getters[getter])
        {
            membres[nom].lu = true;
        }
    }
}

int morts = 0;

for (const string& nom : ordreDeclarations)
{
    const Membre& membre = membres[nom];

    if (!membre.ecrit)
    {
        cout << nom << " JAMAIS_ECRIT\n";
    }
    else if (membre.lu)
    {
        cout << nom << " VIVANT\n";
    }
    else
    {
        cout << nom << " MORT " << membre.premierLieu << '\n';
        ++morts;
    }
}

cout << "MORTS " << morts << '\n';
cout << "IGNORES " << ignores << '\n';

return 0;
}