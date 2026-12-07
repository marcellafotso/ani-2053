#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int main()
{
string mot1, moteur;
cin >> mot1 >> moteur;

int n;
cin >> n;

int echecs = 0;
int aveugles = 0;

for (int i = 0; i < n; ++i)
{
    string nom;
    long long x, y, w, h;
    int fx, fy;

    cin >> nom >> x >> y >> w >> h >> fx >> fy;

    long long u0 = x, v0 = y;
    long long u1 = x + w, v1 = y + h;

    if (fx == 1) swap(u0, u1);
    if (fy == 1) swap(v0, v1);

    long long mu0 = x, mv0 = y;
    long long mu1 = x + w, mv1 = y + h;

    if (moteur == "AVEC_CORRECTION")
    {
        mu0 = u0;
        mv0 = v0;
        mu1 = u1;
        mv1 = v1;
    }

    string verdict;

    if (fx == 0 && fy == 0)
    {
        verdict = "AVEUGLE";
        ++aveugles;
    }
    else if (mu0 == u0 && mv0 == v0 &&
             mu1 == u1 && mv1 == v1)
    {
        verdict = "OK";
    }
    else
    {
        verdict = "ECHEC";
        ++echecs;
    }

    cout << nom << " " << mu0 << " " << mv0 << " "
         << mu1 << " " << mv1 << " " << verdict << '\n';
}

cout << "ECHECS " << echecs << '\n';
cout << "AVEUGLES " << aveugles << '\n';
cout << "DEFAUT_PROUVE " << (echecs > 0 ? "OUI" : "NON") << '\n';

return 0;
}