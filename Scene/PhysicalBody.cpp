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
      )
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