#include "ThermalBasis.hpp"
#include <cmath>
#include <numbers>
#include <stdexcept>

ThermalBasis::ThermalBasis(
    double radius,
    double length,
    ThermalBasisConfig config
) : _radius(radius), _length(length), _config(config)
{
    if (!std::isfinite(_radius) ||
        !std::isfinite(_length) ||
        _radius <= 0.0 ||
        _length <= 0.0)
    {
        throw std::invalid_argument(
            "Invalid cylinder dimensions");
    }

    if (_config.angularOrders == 0 ||
        _config.axialModes == 0)
    {
        throw std::invalid_argument(
            "Invalid thermal basis configuration");
    }

    Build();
}

std::span<const ThermalBasisEntry> ThermalBasis::GetEntries() const noexcept
{
    return _entries;
}

const ThermalBasisEntry& ThermalBasis::GetEntry(std::size_t index) const
{
    return _entries.at(index);
}

std::size_t ThermalBasis::GetSize() const noexcept
{
    return _entries.size();
}

double ThermalBasis::GetRadius() const noexcept
{
    return _radius;
}

double ThermalBasis::GetLength() const noexcept
{
    return _length;
}

ThermalBasisConfig ThermalBasis::GetConfig() const noexcept
{
    return _config;
}

void ThermalBasis::Build()
{
    for (std::uint32_t m = 0; m < _config.angularOrders; ++m)
    {
        const auto roots = BesselHelp::FindRadialRoots(
            m,
            _config.radialModes
        );

        if (m == 0)
        {
            for (std::uint32_t n = 0; n < _config.axialModes; ++n)
            {
                AddMode(0, AngularType::Cosine, 0.0, n);
            }
        }
        for (const double root : roots)
        {
            for (std::uint32_t n = 0; n < _config.axialModes; ++n)
            {
                AddMode(m, AngularType::Cosine, root, n);
                if (m != 0)
                {
                    AddMode(m, AngularType::Sine, root, n);
                }                
            }
        }
    }
}

void ThermalBasis::AddMode(
    std::uint32_t angularOrder,
    AngularType angularType,
    double radialRoot,
    std::uint32_t axialIndex
)
{
    const double radialWaveNumber = 
        radialRoot / _radius;

    const double axialWaveNumber = 
        std::numbers::pi * static_cast<double>(axialIndex) / 
        _length;
    
    ThermalMode mode(
        angularOrder,
        angularType,
        radialWaveNumber,
        axialWaveNumber
    );

    const double normSquared = CalculateNormSquared(mode);
    if (!std::isfinite(normSquared) || normSquared <= 0.0)
    {
        throw std::runtime_error("Invalid thermal mode norm");
    }

    _entries.push_back({
        std::move(mode),
        normSquared
    });
}

double ThermalBasis::CalculateNormSquared(const ThermalMode &mode) const
{
    const double angularNorm = mode.GetAngularOrder() == 0
                                   ? 2.0 * std::numbers::pi
                                   : std::numbers::pi;

    const double axialNorm = mode.GetAxialWaveNumber() == 0
                                 ? _length
                                 : 0.5 * _length;

    const double mu = mode.GetRadialWaveNumber();

    double radialNorm = _radius * _radius / 2.0;

    if (mu != 0)
    {
        const double beta = mu * _radius;

        const double bessel = std::cyl_bessel_j(mode.GetAngularOrder(), beta);

        const double ratio = mode.GetAngularOrder() / beta;

        radialNorm *= (1.0 - ratio * ratio) * bessel * bessel;
    }

    return angularNorm * axialNorm * radialNorm;
}

double ThermalBasis::BesselDerivative(std::uint32_t order, double x) 
{
    return BesselHelp::BesselDerivative(order, x);
}
