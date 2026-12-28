#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

struct Fichier {
string nom;
string lieu;
long long lignes;
};

int main() {
int n;
cin >> n;

vector<Fichier> fichiers;
unordered_map<string, int> indice;

vector<long long> totalLieu;
vector<string> lieux;
unordered_map<string, int> indiceLieu;

long long total = 0;

for (int i = 0; i < n; i++) {
    Fichier f;
    cin >> f.nom >> f.lieu >> f.lignes;

    fichiers.push_back(f);
    indice[f.nom] = i;
    total += f.lignes;

    if (indiceLieu.find(f.lieu) == indiceLieu.end()) {
        indiceLieu[f.lieu] = lieux.size();
        lieux.push_back(f.lieu);
        totalLieu.push_back(0);
    }

    totalLieu[indiceLieu[f.lieu]] += f.lignes;
}

vector<vector<int>> inclusions(n);
vector<int> indegree(n, 0);

int m;
cin >> m;

for (int i = 0; i < m; i++) {
    string a, b;
    cin >> a >> b;

    int source = indice[a];
    int cible = indice[b];

    inclusions[source].push_back(cible);
    indegree[cible]++;
}

vector<int> entrees;

for (int i = 0; i < n; i++) {
    if (indegree[i] == 0) {
        entrees.push_back(i);
    }
}

long long totalEntrees = 0;
long long meilleurAvec = -1;
int meilleurIndice = -1;

for (int depart : entrees) {
    vector<bool> visite(n, false);
    vector<int> pile;

    pile.push_back(depart);
    visite[depart] = true;

    long long avec = 0;

    while (!pile.empty()) {
        int courant = pile.back();
        pile.pop_back();

        avec += fichiers[courant].lignes;

        for (int voisin : inclusions[courant]) {
            if (!visite[voisin]) {
                visite[voisin] = true;
                pile.push_back(voisin);
            }
        }
    }

    long long seul = fichiers[depart].lignes;
    totalEntrees += seul;

    cout << fichiers[depart].nom
         << " SEUL " << seul
         << " AVEC " << avec << '\n';

    if (avec > meilleurAvec) {
        meilleurAvec = avec;
        meilleurIndice = depart;
    }
}

for (int i = 0; i < (int)lieux.size(); i++) {
    cout << "LIEU " << lieux[i]
         << " " << totalLieu[i] << '\n';
}

long long cachees = total - totalEntrees;

cout << "TOTAL " << total << '\n';
cout << "ENTREES " << totalEntrees << '\n';
cout << "CACHEES " << cachees << '\n';

if (meilleurIndice == -1) {
    cout << "COMMENCER_PAR AUCUN\n";
    cout << "PART 0\n";
} else {
    cout << "COMMENCER_PAR "
         << fichiers[meilleurIndice].nom << '\n';

    long long part = 0;

    if (total > 0) {
        part = (long long)(
            100.0L * meilleurAvec / total
        );
    }

    cout << "PART " << part << '\n';
}

return 0;
}