#pragma once
class Rocket
{
private:
	double m_y;
	double m_v;
	double m_dryMass; 
	double m_fuelMass; 
	double m_maxThrustN; 
	double m_isp;
	double m_lastThrustN;
	bool m_crashed;
public:
	Rocket(double dryMass, double fuelMass, double maxThrustN, double isp);
	void Update(double commandedThrustN, double dt, double g);
	double GetY() const;
	double GetV() const;
	double GetFuelMass() const;
	double GetTotalMass() const;
	double GetLastThrustN() const;
	bool IsCrashed() const;
	bool HasFuel() const;
};

