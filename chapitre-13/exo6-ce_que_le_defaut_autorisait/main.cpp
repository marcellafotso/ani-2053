#include <iostream>
#include <string>

using namespace std;

int main()
{
string fenetreLabel;
long long W, H;

cin >> fenetreLabel >> W >> H;

string vueLabel, zoomLabel;
long long cx, cy, z;

cin >> vueLabel >> cx >> cy >> zoomLabel >> z;

long long n;
cin >> n;

long long repares = 0;
long long casses = 0;
long long intacts = 0;

for (long long i = 0; i < n; ++i)
{
    string nom, genre;
    long long x, y;

    cin >> nom >> genre >> x >> y;

    long long donneX = x;
    long long donneY = y;

    if (genre == "MAIN")
    {
        donneX = (x - cx) * z + W / 2;
        donneY = (y - cy) * z + H / 2;
    }

    long long avantX = donneX;
    long long avantY = donneY;

    long long apresX = (donneX - cx) * z + W / 2;
    long long apresY = (donneY - cy) * z + H / 2;

    long long vouluX = x;
    long long vouluY = y;

    if (genre != "ECRAN")
    {
        vouluX = (x - cx) * z + W / 2;
        vouluY = (y - cy) * z + H / 2;
    }

    bool justeAvant =
        (avantX == vouluX && avantY == vouluY);

    bool justeApres =
        (apresX == vouluX && apresY == vouluY);

    string statut;

    if (justeAvant && justeApres)
    {
        statut = "INTACT";
        ++intacts;
    }
    else if (!justeAvant && justeApres)
    {
        statut = "REPARE";
        ++repares;
    }
    else
    {
        statut = "CASSE";
        ++casses;
    }

    cout << nom
         << " AVANT " << avantX << " " << avantY
         << " APRES " << apresX << " " << apresY
         << " " << statut << '\n';
}

cout << "REPARES " << repares << '\n';
cout << "CASSES " << casses << '\n';
cout << "INTACTS " << intacts << '\n';

return 0;
}