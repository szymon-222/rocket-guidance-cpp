#include <iostream>
#include <cmath>
#include <iomanip>

#include "Rocket.h"
#include "GuidanceController.h"

int main()
{

    Rocket rocket(1000.0, 500.0, 30000.0, 80.0); 
    GuidanceController controller(1.0, 2.0);

    const double g = 9.81;
    const double targetY = 100.0;
    const double dt = 0.1;
    const int maxSteps = 250; 

    const double posTol = 0.5;
    const double velTol = 0.5;

    int step = 0;
    bool fuelEmptyLogged = false;

    std::cout << std::fixed << std::setprecision(2);


    while ((std::abs(targetY - rocket.GetY()) > posTol || std::abs(rocket.GetV()) > velTol)
        && step < maxSteps
        && !rocket.IsCrashed())
    {

        double cmdThrust = controller.ComputeThrustCommand(
            targetY,
            rocket.GetY(),
            rocket.GetV(),
            rocket.GetTotalMass(),
            g
        );


        rocket.Update(cmdThrust, dt, g);
        step++;

        double time = step * dt;
        double error = targetY - rocket.GetY();


        if (!rocket.HasFuel() && !fuelEmptyLogged)
        {
            std::cout << ">>> [t=" << time << " s] MECO: brak paliwa!\n";
            fuelEmptyLogged = true;
        }


        if (step % 5 == 0 || rocket.IsCrashed())
        {
            std::cout << "t: " << time << " s"
                << " | y: " << rocket.GetY() << " m"
                << " | v: " << rocket.GetV() << " m/s"
                << " | ciag: " << rocket.GetLastThrustN() << " N"
                << " | paliwo: " << rocket.GetFuelMass() << " kg"
                << " | blad: " << error << " m\n";
        }
    }

    double finalTime = step * dt;
    double finalError = targetY - rocket.GetY();

    if (rocket.IsCrashed())
    {
        std::cout << "Rakieta uderzyla w ziemie! Czas: " << finalTime << " s"
            << " | predkosc uderzenia: " << rocket.GetV() << " m/s"
            << " | paliwo: " << rocket.GetFuelMass() << " kg\n";
    }
    else if (std::abs(finalError) <= posTol && std::abs(rocket.GetV()) <= velTol)
    {
        std::cout << "Sukces! Stabilny zawis. Koncowy czas: " << finalTime << " s"
            << " | y: " << rocket.GetY() << " m"
            << " | v: " << rocket.GetV() << " m/s"
            << " | pozostale paliwo: " << rocket.GetFuelMass() << " kg\n";
    }
    else
    {
        std::cout << "Limit czasu: " << finalTime << " s"
            << " | y: " << rocket.GetY() << " m"
            << " | v: " << rocket.GetV() << " m/s"
            << " | blad: " << finalError << " m"
            << " | paliwo: " << rocket.GetFuelMass() << " kg\n";
    }

    return 0;
}