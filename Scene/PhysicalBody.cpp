#include "PhysicalBody.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

PhysicalBody::PhysicalBody(
    const RodGeometry& geometry,
    const Material& material,
    shared_ptr<const ThermalBasis> basis,
    double initialTemperature
)
    : _geometry(geometry),
      _material(material),
      _thermalState(
          std::move(basis),
          initialTemperature
      ),
      _source(_thermalState.GetSize(), 0.0),
      _referenceTemperature(initialTemperature)
{
    if (!std::isfinite(_geometry.radius) ||
        _geometry.radius <= 0.0 ||
        !std::isfinite(_geometry.length) ||
        _geometry.length <= 0.0)
    {
        throw std::invalid_argument(
            "Invalid body geometry"
        );
    }

    const auto& thermalBasis =
        _thermalState.GetBasis();

    if (thermalBasis.GetRadius() != _geometry.radius ||
        thermalBasis.GetLength() != _geometry.length)
    {
        throw std::invalid_argument(
            "Thermal basis does not match body geometry"
        );
    }
}

const RodGeometry& PhysicalBody::GetGeometry() const noexcept
{
    return _geometry;
}

const Material& PhysicalBody::GetMaterial() const noexcept
{
    return _material;
}

ThermalState& PhysicalBody::GetThermalState() noexcept
{
    return _thermalState;
}

const ThermalState& PhysicalBody::GetThermalState() const noexcept
{
    return _thermalState;
}

double PhysicalBody::GetMass() const noexcept // поскольку рассматриваем цилиндр
{                                             // с равномерно распределённой массой
    return _material.GetDensity() *
           _geometry.GetVolume();
}
void PhysicalBody::ClearHeater()
{
    for (auto& value : _source.GetSpan()) value = 0.0;
}

void PhysicalBody::SetSurfaceHeater(double power, double phi, double z, double width)
{
    if (!std::isfinite(power) || !std::isfinite(phi) || !std::isfinite(z) ||
        std::abs(z) > _geometry.length / 2 || !std::isfinite(width) || width <= 0)
        throw std::invalid_argument("Invalid heater parameters");

    const double s = z + _geometry.length / 2;
    const auto entries = _thermalState.GetBasis().GetEntries();
    for (std::size_t i = 0; i < entries.size(); ++i)
    {
        const auto& [mode, norm] = entries[i];
        // Сглаживание точечного источника вдоль боковой поверхности.
        const double k = mode.GetAngularOrder() / _geometry.radius;
        const double q = mode.GetAxialWaveNumber();
        const double weight = std::exp(-0.5 * width * width * (k*k + q*q));
        _source[i] = power * weight * mode.Evaluate(_geometry.radius, phi, s)
                   / (_material.GetVolumetricHeatCapacity() * norm);
    }
}
