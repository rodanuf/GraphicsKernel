#pragma once

#include <concepts>

#include "Vec.hpp"
#include "ThermalState.hpp"

namespace TemperatureField
{
    double Evaluate(
        const ThermalState &state,
        double x,
        double y,
        double z);
        
    double Evaluate(
        const ThermalState &state,
        const Vec<double, 3> &restPosition);

    double Evaluate(
        const ThermalState &state,
        const Vec<float, 3> &restPostion);

    double EvaluateCylindrical(
        const ThermalState &state,
        double r,
        double phi,
        double s);
};

