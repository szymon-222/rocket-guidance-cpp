#pragma once

class GuidanceController
{
private:
    double m_kp;
    double m_kd;

public:
    GuidanceController(double kp, double kd);
    double ComputeThrustCommand(double targetY, double currentY, double currentV, double totalMass, double g) const;
};