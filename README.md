# Rocket Guidance (C++)

Symulator pionowego lotu rakiety. Regulator PD steruje ciągiem silnika tak, żeby rakieta doleciała na zadaną wysokość i zawisła.

## Jak to działa

- `Rocket` przechowuje stan lotu (wysokość, prędkość, paliwo), ogranicza ciąg do możliwości silnika, liczy zużycie paliwa na podstawie impulsu właściwego i całkuje ruch metodą Eulera.
- `GuidanceController` wylicza komendę ciągu na podstawie błędu wysokości i aktualnej prędkości.
- `poligonMain.cpp` prowadzi pętlę symulacji i co 0,5 s wypisuje telemetrię. Symulacja kończy się zawisem, rozbiciem albo po 25 s.

Prawo sterowania:

```
a = g + Kp * (wysokosc_docelowa - wysokosc) - Kd * predkosc
ciag = masa * a
```

## Parametry symulacji

| Parametr | Wartość |
| --- | --- |
| Masa sucha | 1000 kg |
| Paliwo | 500 kg |
| Maksymalny ciąg | 30 000 N |
| Impuls właściwy | 80 s |
| Wzmocnienia Kp / Kd | 1,0 / 2,0 |
| Wysokość docelowa | 100 m |
| Krok czasowy | 0,1 s |
| Tolerancja zawisu | ±0,5 m i ±0,5 m/s |

## Uruchomienie

Visual Studio 2026 (toolset v145, C++20): otwórz `poligonMain.slnx` i naciśnij Ctrl+F5.

Bez Visual Studio, przez g++:

```
g++ -std=c++20 poligonMain/*.cpp -o rocket
./rocket
```

## Przykładowy wynik

Wybrane linie z jednego przebiegu: pełny ciąg na starcie, potem ciąg spada do zera (hamowanie grawitacją) i łagodne dojście do 100 m.

```
t: 0.50 s | y: 1.55 m | v: 5.17 m/s | ciag: 30000.00 N | paliwo: 480.89 kg | blad: 98.45 m
t: 2.50 s | y: 34.66 m | v: 27.21 m/s | ciag: 30000.00 N | paliwo: 404.43 kg | blad: 65.34 m
t: 3.50 s | y: 62.13 m | v: 24.32 m/s | ciag: 0.00 N | paliwo: 392.11 kg | blad: 37.87 m
t: 7.00 s | y: 97.10 m | v: 2.28 m/s | ciag: 11005.86 N | paliwo: 370.48 kg | blad: 2.90 m
Sukces! Stabilny zawis. Koncowy czas: 9.40 s | y: 99.54 m | v: 0.37 m/s | pozostale paliwo: 333.23 kg
```

## Uproszczenia modelu

Ruch tylko w pionie, bez oporu powietrza, ze stałym przyspieszeniem grawitacyjnym i stałym impulsem właściwym.
