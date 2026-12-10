#include "ThermalMode.hpp"
#include <cmath>
#include <stdexcept>


ThermalMode::ThermalMode(
    std::uint32_t angualrOrder,
    AngularType angularType,
    double radialWaveNumber,
    double axialWaveNumber
)
    : _angularOrder(angualrOrder),
      _angularType(angularType),
      _radialWaveNumber(radialWaveNumber),
      _axialWaveNumber(axialWaveNumber)
{
    if (!std::isfinite(_radialWaveNumber) ||
        !std::isfinite(_axialWaveNumber) ||
        _radialWaveNumber < 0.0 ||
        _axialWaveNumber < 0.0)
    {
       throw std::invalid_argument(
            "Invalid wave number"
       );
    }

    if (_angularOrder == 0 && 
        _angularType == AngularType::Sine)
    {
        throw std::invalid_argument(
            "Zero-order sine mode is invalid"
        );
    }

    if (_angularOrder != 0 &&
        _radialWaveNumber == 0.0)
    {
        throw std::invalid_argument(
            "Invalid zero radial wave number"
        );
    }
}

double ThermalMode::Evaluate(
    double r,
    double phi,
    double z
) const
{
    const double m = static_cast<double>(_angularOrder);

    const double radialPart = std::cyl_bessel_j(
        m,
        _radialWaveNumber * r
    );

    const double angularPart = 
        _angularType == AngularType::Cosine ? std::cos(m * phi) : std::sin(m * phi);
    
    const double axialPart = 
        std::cos(_axialWaveNumber * z);
    
    return radialPart * angularPart * axialPart;
}

double ThermalMode::GetEigenvalue() const noexcept
{
    return 
        _radialWaveNumber * _radialWaveNumber + 
        _axialWaveNumber * _axialWaveNumber;
}

std::uint32_t ThermalMode::GetAngularOrder() const noexcept
{
    return _angularOrder;
}

AngularType ThermalMode::GetAngularType() const noexcept
{
    return _angularType;
}

double ThermalMode::GetRadialWaveNumber() const noexcept
{
    return _radialWaveNumber;
}

double ThermalMode::GetAxialWaveNumber() const noexcept
{
    return _axialWaveNumber;
}