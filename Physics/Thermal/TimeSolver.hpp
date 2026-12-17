#pragma once

#include "ThermalState.hpp"

namespace TimeSolver
{
    void Step(
        ThermalState& state,
        double thermalDiffusity,
        double dt
    );

    void Step(
        ThermalState& state,
        double thermalDiffusivity,
        double dt,
        std::span<const double> sourceCoefficients
    );

};