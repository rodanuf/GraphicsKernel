#include "TemperatureField.hpp"


#include <cmath>

double TemperatureField::Evaluate(
    const ThermalState &state,
    double x,
    double y,
    double z)
{
    const double r = std::hypot(x, y);

    const double phi = std::atan2(y, x);
    const double s =
        z + state.GetBasis().GetLength() / 2.0;

    return EvaluateCylindrical(
        state, r, phi, s);
}

double TemperatureField::Evaluate(
    const ThermalState &state,
    const Vec<double, 3> &restPosition
)
{
    return Evaluate(state, restPosition[0], restPosition[1], restPosition[2]);
}

double TemperatureField::Evaluate(
    const ThermalState &state,
    const Vec<float, 3> &restPosition
)
{
    return Evaluate(
        state,
        static_cast<double>(restPosition[0]),
        static_cast<double>(restPosition[1]),
        static_cast<double>(restPosition[2])
    );
}

double TemperatureField::EvaluateCylindrical(
    const ThermalState &state,
    double r,
    double phi,
    double s)
{
    const auto entries =
        state.GetBasis().GetEntries();

    const auto &coefficients =
        state.GetCoefficients();

    double temperature = 0.0;

    for (std::size_t i = 0; i < entries.size(); ++i)
    {
        temperature += coefficients[i] *
                    entries[i].mode.Evaluate(r, phi, s);
    }

    return temperature;
}