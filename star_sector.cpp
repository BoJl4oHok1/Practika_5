#include iostream;
#include cmath;
#include cstdlib;
#include ctime;
#include iomanip;
using namespace std;

const int N = 5;
const int M = 5;

int countPlanets(char sector[N][M]) {
    int count = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            if (sector[i][j] == 'O')
                count++;
    return count;
}

void findClosestPlanet(char sector[N][M]) {
    int blackHoleX = -1, blackHoleY = -1;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (sector[i][j] == 'X') {
                blackHoleX = i;
                blackHoleY = j;
                break;
            }
        }
        if (blackHoleX != -1) break;
    }

    if (blackHoleX == -1) {
        cout << "Чёрная дыра не найдена!\n";
        return;
    }

    double minDistance = 1e9;
    int closestX = -1, closestY = -1;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (sector[i][j] == 'O') {
                double distance = sqrt(pow(i - blackHoleX, 2) + pow(j - blackHoleY, 2));
                if (distance < minDistance) {
                    minDistance = distance;
                    closestX = i;
                    closestY = j;
                }
            }
        }
    }

    if (closestX != -1) {
        cout << "\nБлижайшая планета к чёрной дыре находится в (" 
             << closestX << ", " << closestY << ")\n";
        cout << fixed << setprecision(2);
        cout << "Расстояние: " << minDistance << endl;
    } else {
        cout << "Планеты не найдены.\n";
    }
}

int main() {
    srand(time(0));

    char sector[N][M];
    char symbols[] = {'*', 'O', '*', 'O', '*', '*', 'O', '*', 'X', '*'};

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            sector[i][j] = symbols[rand() % 10];
        }
    }

    cout << "Карта звёздного сектора:\n";
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cout << sector[i][j] << " ";
        }
        cout << endl;
    }

    int planets = countPlanets(sector);
    cout << "\nКоличество планет: " << planets << endl;

    findClosestPlanet(sector);

    return 0;
}
