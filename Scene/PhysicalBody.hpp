#pragma once

#include <memory>

#include "RodGeometry.hpp"
#include "Material.hpp"
#include <ThermalState.hpp>
#include <ThermalBasis.hpp>
#include <shared_ptr.hpp>

class PhysicalBody
{
private:
    RodGeometry _geometry;
    Material _material;
    ThermalState _thermalState;

public:
    PhysicalBody() = default;
    PhysicalBody(
        const RodGeometry& geometry,
        const Material& material,
        shared_ptr<const ThermalBasis> basis,
        double initialTemperature
    );

    const RodGeometry& GetGeometry() const noexcept;
    const Material& GetMaterial() const noexcept;

    ThermalState& GetThermalState() noexcept;
    const ThermalState& GetThermalState() const noexcept;

    double GetMass() const noexcept;
};