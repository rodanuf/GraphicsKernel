#include "ThermalState.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

ThermalState::ThermalState(
    shared_ptr<const ThermalBasis> basis,
    double initialTemperature)
    : _basis(std::move(basis)),
      _time(0.0)
{
    if (!_basis)
    {
        throw std::invalid_argument(
            "Thermal basis is null");
    }

    if (_basis->GetSize() == 0)
    {
        throw std::invalid_argument(
            "Thermal basis is empty");
    }

    _coefficients = Vec<double>(_basis->GetSize());

    Reset(initialTemperature);
}

void ThermalState::Reset(
    double temperature,
    double time)
{

    if (!_basis || !std::isfinite(temperature) || !std::isfinite(time) || time < 0)
        throw std::invalid_argument("Invalid initial state");

    auto coefficients = _coefficients.GetSpan();

    std::fill(
        coefficients.begin(),
        coefficients.end(),
        0.0);

    _coefficients[0] = temperature;

    _time = time;
}

void ThermalState::SetSolution(Vec<double> coefficients, double time)
{
    if (coefficients.GetSize() != _basis->GetSize())
    {
        throw std::invalid_argument(
            "Invalid coefficient count");
    }

    if (!std::isfinite(time) || time < 0.0)
    {
        throw std::invalid_argument(
            "Invalid simulation time");
    }

    for (int i = 0; i < _coefficients.GetSize(); i++)
    {
        if (!std::isfinite(coefficients[i]))
        {
            throw std::logic_error("Coefficient is infinite");
        }
    }

    _coefficients = coefficients;
    _time = time;
}

const ThermalBasis& ThermalState::GetBasis() const noexcept
{
    return *_basis;
}

std::span<const double> ThermalState::GetCoefficients() const noexcept
{
    return _coefficients.GetSpan();
}

double ThermalState::GetCoefficient(std::size_t index) const
{
    return _coefficients[index];
}

std::size_t ThermalState::GetSize() const noexcept
{
    return _coefficients.GetSize();
}

double ThermalState::GetTime() const noexcept
{
    return _time;
}