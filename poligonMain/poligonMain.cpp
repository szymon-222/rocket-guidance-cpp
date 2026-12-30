#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

int main()
{

    double y = 0.0;
    double v = 0.0;
    double cel = 100.0;
    double g = 9.81;
    double maxCiag = 25.0;
    double kp = 1.0;
    double kd = 2.0;
    double dt = 0.1;
    int krok = 0;
    int maxKrokow = 250;
    double tolPozycji = 0.5; 
    double tolPredkosci = 0.5;
    bool rozbita = false;

    while ((abs(cel - y) > tolPozycji || abs(v) > tolPredkosci) && krok < maxKrokow && !rozbita)
    {
        double blad = cel - y;
        double aSilnik = g + kp * blad - kd * v;
        aSilnik = clamp(aSilnik, 0.0, maxCiag);
        double a = aSilnik - g;
        v += a * dt;
        y += v * dt;
        krok++;
        double czas = krok * dt;
        if (y < 0.0) {
            y = 0.0;
            rozbita = true;
        }
        if (krok % 5 == 0) {
            cout << "Czas: " << czas << " | y: " << y << " | v: " << v << " | aSilnik: " << aSilnik << " | Blad: " << (cel - y) << "\n";

        }

    }


    if (rozbita)
    {
        cout << "Rakieta uderzyla w ziemie! Czas: " << (krok * dt) << " | predkosc uderzenia: " << v;
    }
    else if (abs(cel - y) <= tolPozycji && abs(v) <= tolPredkosci) {
        cout << "Sukces! Stabilny zawis. Konczowy czas: " << (krok * dt) << " | y: " << y << " | v: " << v;
    }
    else
    {
        cout << "Limit czasu: " << (krok * dt) << " | y: " << y << " | v: " << v << " | blad: " << (cel - y);
    }

    return 0;
}