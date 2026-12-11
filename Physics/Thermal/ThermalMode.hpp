#pragma once

#include <cstdint>

enum class AngularType
{
    Cosine,
    Sine
};

class ThermalMode
{
private:
    std::uint32_t _angularOrder;
    AngularType _angularType;

    double _radialWaveNumber;
    double _axialWaveNumber;

public:
    ThermalMode(
        std::uint32_t angularOrder,
        AngularType angularType,
        double radialWaveNumber,
        double axialWaveNumber
    );

    double Evaluate(
        double r,
        double phi,
        double z
    ) const;
    double GetEigenvalue() const noexcept;
    std::uint32_t GetAngularOrder() const noexcept;

    AngularType GetAngularType() const noexcept;

    double GetRadialWaveNumber() const noexcept;
    double GetAxialWaveNumber() const noexcept;

};