#pragma once

#include <cstddef>
#include <memory>
#include <span>
#include <Vec.hpp>
#include <shared_ptr.hpp>

#include "ThermalBasis.hpp"

class ThermalState
{
private:
    shared_ptr<const ThermalBasis> _basis;
    Vec<double> _coefficients;
    double _time;

public:
    ThermalState() = default;
    ThermalState( 
        shared_ptr<const ThermalBasis> basis,
        double initialTemperature
    );

    void Reset(double temperature, double time = 0.0);
    void SetSolution(Vec<double> coefficients, double time);

    const ThermalBasis& GetBasis() const noexcept;
    std::span<const double> GetCoefficients() const noexcept;
    double GetCoefficient(std::size_t index) const;
    double GetTime() const noexcept;
    std::size_t GetSize() const noexcept;

};