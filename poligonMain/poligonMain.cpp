#include <iostream>
#include <cmath>
#include <algorithm>

using namespace std;

int main()
{
    // 1. Parametry startowe symulacji
    double y = 0.0;
    double cel = 105.0;
    double kp = 2.2;
    double maxKrok = 10.0;
    double tolerancja = 0.1;
    int tura = 0;
    int maxTur = 50;

    // 2. Petla sterowania
    while (abs(cel - y) > tolerancja && tura < maxTur)
    {
        double blad = cel - y;
        double krok = kp * blad;
        krok = clamp(krok, -maxKrok, maxKrok);
        y += krok;
        tura++;
        blad = cel - y;
        cout << "Tura: " << tura << " | y: " << y << " | krok: " << krok << " | blad: " << blad << "\n";
    }

    // 3. Raport koncowy
    if (abs(cel - y) <= tolerancja)
    {
        cout << "Sukces! Trafiono w cel. Liczba tur: " << tura << " koncowe y: " << y << "\n";
    }
    else
    {
        cout << "Osiagnieto limit tur bez trafienia. Ostatnia wartosc y: " << y << "\n";
    }

    return 0;
}