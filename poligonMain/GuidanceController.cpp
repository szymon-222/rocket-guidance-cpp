#include "GuidanceController.h"

GuidanceController::GuidanceController(double kp, double kd)
    : m_kp(kp),
    m_kd(kd)
{
    if (m_kp < 0.0) m_kp = 0.0;
    if (m_kd < 0.0) m_kd = 0.0;
}

double GuidanceController::ComputeThrustCommand(double targetY, double currentY, double currentV, double totalMass, double g) const
{
    if (totalMass <= 0.0)
    {
        return 0.0;
    }

    double error = targetY - currentY;
    double desiredAccel = g + m_kp * error - m_kd * currentV;

    return totalMass * desiredAccel;
}