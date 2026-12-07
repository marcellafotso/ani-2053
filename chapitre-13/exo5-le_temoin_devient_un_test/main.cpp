#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main()
{
string textureLabel;
int W, H;

cin >> textureLabel >> W >> H;

vector<vector<int>> texture(H, vector<int>(W));

for (int y = 0; y < H; ++y)
{
    for (int x = 0; x < W; ++x)
    {
        cin >> texture[y][x];
    }
}

int k;
cin >> k;

int aveugles = 0;
int echecs = 0;

for (int t = 0; t < k; ++t)
{
    string nom, flip;
    cin >> nom >> flip;

    vector<vector<int>> obtenue(H, vector<int>(W));

    for (int y = 0; y < H; ++y)
    {
        for (int x = 0; x < W; ++x)
        {
            cin >> obtenue[y][x];
        }
    }

    bool flipX = (flip == "X" || flip == "XY");
    bool flipY = (flip == "Y" || flip == "XY");

    int pixelX = -1;
    int pixelY = -1;
    int attendu = 0;

    for (int y = 0; y < H && pixelX == -1; ++y)
    {
        for (int x = 0; x < W; ++x)
        {
            int sourceX = flipX ? W - 1 - x : x;
            int sourceY = flipY ? H - 1 - y : y;

            int valeurAttendue = texture[sourceY][sourceX];

            if (valeurAttendue != texture[y][x])
            {
                pixelX = x;
                pixelY = y;
                attendu = valeurAttendue;
                break;
            }
        }
    }

    if (pixelX == -1)
    {
        cout << nom << " AVEUGLE\n";
        ++aveugles;
    }
    else
    {
        int differences = 0;

        for (int y = 0; y < H; ++y)
        {
            for (int x = 0; x < W; ++x)
            {
                int sourceX = flipX ? W - 1 - x : x;
                int sourceY = flipY ? H - 1 - y : y;

                int valeurAttendue = texture[sourceY][sourceX];

                if (obtenue[y][x] != valeurAttendue)
                {
                    ++differences;
                }
            }
        }

        cout << nom << " PIXEL "
             << pixelX << " " << pixelY
             << " ATTENDU " << attendu << " ";

        if (differences == 0)
        {
            cout << "OK\n";
        }
        else
        {
            cout << "ECHEC " << differences << '\n';
            ++echecs;
        }
    }
}

cout << "AVEUGLES " << aveugles << '\n';
cout << "ECHECS " << echecs << '\n';

return 0;
}