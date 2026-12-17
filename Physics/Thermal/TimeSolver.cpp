#include "TimeSolver.hpp"
#include "Vec.hpp"

#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>

void TimeSolver::Step(
    ThermalState& state,
    double thermalDiffusivity,
    double dt
)
{
    if (!std::isfinite(thermalDiffusivity) ||
            thermalDiffusivity <= 0.0)
        {
            throw std::invalid_argument(
                "Invalid thermal diffusivity"
            );
        }

        if (!std::isfinite(dt) || dt < 0.0)
        {
            throw std::invalid_argument(
                "Invalid time step"
            );
        }

        if (dt == 0.0)
        {
            return;
        }

        const auto entries =
            state.GetBasis().GetEntries();

        const auto& coefficients =
            state.GetCoefficients();

        Vec<double> nextCoefficients(
            state.GetSize()
        );

        for (std::size_t i = 0;
             i < state.GetSize();
             ++i)
        {
            const double eigenvalue =
                entries[i].mode.GetEigenvalue();

            const double gamma =
                thermalDiffusivity * eigenvalue;

            nextCoefficients[i] =
                coefficients[i] *
                std::exp(-gamma * dt);
        }

        state.SetSolution(
            std::move(nextCoefficients),
            state.GetTime() + dt
        );
}

void TimeSolver::Step(
    ThermalState& state,
    double thermalDiffusivity,
    double dt,
    std::span<const double> sourceCoefficients
)
{
    if (!std::isfinite(thermalDiffusivity) ||
        thermalDiffusivity <= 0.0)
    {
        throw std::invalid_argument(
            "Invalid thermal diffusivity"
        );
    }

    if (!std::isfinite(dt) || dt < 0.0)
    {
        throw std::invalid_argument(
            "Invalid time step"
        );
    }

    if (sourceCoefficients.size() != state.GetSize())
    {
        throw std::invalid_argument(
            "Invalid source coefficients size"
        );
    }

    if (dt == 0.0)
    {
        return;
    }

    const auto entries =
        state.GetBasis().GetEntries();

    const auto& coefficients =
        state.GetCoefficients();

    Vec<double> nextCoefficients(state.GetSize());

    for (std::size_t i = 0; i < state.GetSize(); ++i)
    {
        const double eigenvalue =
            entries[i].mode.GetEigenvalue();

        const double gamma =
            thermalDiffusivity * eigenvalue;

        const double source =
            sourceCoefficients[i];

        if (!std::isfinite(source))
        {
            throw std::invalid_argument(
                "Invalid source coefficient"
            );
        }

        if (gamma == 0.0)
        {
            nextCoefficients[i] =
                coefficients[i] + source * dt;
        }
        else
        {
            const double decay =
                std::exp(-gamma * dt);

            const double sourceFactor =
                -std::expm1(-gamma * dt) / gamma;

            nextCoefficients[i] =
                coefficients[i] * decay +
                source * sourceFactor;
        }
    }

    state.SetSolution(
        std::move(nextCoefficients),
        state.GetTime() + dt
    );
}