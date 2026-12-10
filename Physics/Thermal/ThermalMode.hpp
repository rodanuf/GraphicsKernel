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

    [[nodiscard]]
    double Evaluate(
        double r,
        double phi,
        double z
    ) const;

    [[nodiscard]]
    double GetEigenvalue() const noexcept;

    [[nodiscard]]
    std::uint32_t GetAngularOrder() const noexcept;

    [[nodiscard]]
    AngularType GetAngularType() const noexcept;

    [[nodiscard]]
    double GetRadialWaveNumber() const noexcept;

    [[nodiscard]]
    double GetAxialWaveNumber() const noexcept;

};