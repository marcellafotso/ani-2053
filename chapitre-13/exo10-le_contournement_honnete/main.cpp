#include <iostream>
#include <string>

using namespace std;

int main()
{
int n;
cin >> n;

int descendre = 0;
int contourner = 0;
int chercher = 0;
int honnetes = 0;

for (int i = 0; i < n; ++i)
{
    string nom;
    string label;
    string droit, temoin, genre;
    string commentaire, reversible, retrait;

    int correction, livraison, fichiers;

    cin >> nom;
    cin >> label >> droit;
    cin >> label >> temoin;
    cin >> label >> genre;
    cin >> label >> correction;
    cin >> label >> livraison;
    cin >> label >> fichiers;
    cin >> label >> commentaire;
    cin >> label >> reversible;
    cin >> label >> retrait;

    string decision;
    string qualite = "";

    if (droit == "NON")
    {
        decision = "CONTOURNER";
    }
    else if (temoin == "NON")
    {
        decision = "CHERCHER";
    }
    else if (correction > livraison)
    {
        decision = "CONTOURNER_ET_TICKET";
    }
    else
    {
        decision = "DESCENDRE";
    }

    if (decision == "DESCENDRE")
    {
        ++descendre;
    }
    else if (decision == "CHERCHER")
    {
        ++chercher;
    }
    else
    {
        ++contourner;

        if (commentaire == "NON")
        {
            qualite = "SILENCIEUX";
        }
        else if (fichiers > 1 || reversible == "NON")
        {
            qualite = "DEUXIEME_COUCHE";
        }
        else if (retrait == "NON")
        {
            qualite = "SANS_RETRAIT";
        }
        else
        {
            qualite = "HONNETE";
            ++honnetes;
        }
    }

    cout << nom << " " << decision;

    if (decision == "CONTOURNER" ||
        decision == "CONTOURNER_ET_TICKET")
    {
        cout << " " << qualite;
    }

    if (genre == "CONCEPTION" && decision != "CHERCHER")
    {
        cout << " ANNONCER";
    }

    cout << '\n';
}

cout << "DESCENDRE " << descendre << '\n';
cout << "CONTOURNER " << contourner << '\n';
cout << "CHERCHER " << chercher << '\n';
cout << "HONNETES " << honnetes << '\n';

return 0;
}