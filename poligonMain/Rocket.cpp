#include "Rocket.h"
#include <algorithm>

Rocket::Rocket(double dryMass, double fuelMass, double maxThrustN, double isp)
    : m_y(0.0),
    m_v(0.0),
    m_dryMass(dryMass),
    m_fuelMass(fuelMass),
    m_maxThrustN(maxThrustN),
    m_isp(isp),
    m_lastThrustN(0.0),
    m_crashed(false)
{
    if (m_dryMass <= 0.0) m_dryMass = 1.0;
    if (m_fuelMass < 0.0) m_fuelMass = 0.0;
    if (m_maxThrustN < 0.0) m_maxThrustN = 0.0;
    if (m_isp <= 0.0) m_isp = 1.0;
}

void Rocket::Update(double commandedThrustN, double dt, double g)
{
    if (m_crashed || dt <= 0.0 || g <= 0.0)
    {
        return;
    }

    double thrustN = 0.0;
    if (m_fuelMass > 0.0)
    {
        thrustN = std::clamp(commandedThrustN, 0.0, m_maxThrustN);
    }

    double burnedFuel = (thrustN / (m_isp * g)) * dt;
    if (burnedFuel > m_fuelMass)
    {
        thrustN = (m_fuelMass / dt) * m_isp * g;
        m_fuelMass = 0.0;
    }
    else
    {
        m_fuelMass -= burnedFuel;
    }

    m_lastThrustN = thrustN;


    double accel = (thrustN / GetTotalMass()) - g;
    m_v += accel * dt;
    m_y += m_v * dt;


    if (m_y < 0.0)
    {
        m_y = 0.0;
        m_crashed = true;
    }
}

double Rocket::GetY() const
{
    return m_y;
}

double Rocket::GetV() const
{
    return m_v;
}

double Rocket::GetFuelMass() const
{
    return m_fuelMass;
}

double Rocket::GetTotalMass() const
{
    return m_dryMass + m_fuelMass;
}

double Rocket::GetLastThrustN() const
{
    return m_lastThrustN;
}

bool Rocket::IsCrashed() const
{
    return m_crashed;
}

bool Rocket::HasFuel() const
{
    return m_fuelMass > 0.0;
}