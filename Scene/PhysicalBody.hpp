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
    Vec<double> _source;
    double _referenceTemperature = 0.0;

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

    double GetReferenceTemperature() const noexcept { return _referenceTemperature; }
    std::span<const double> GetSource() const noexcept { return _source.GetSpan(); }
    void SetSurfaceHeater(double power, double phi, double z, double width);
    void ClearHeater();

    double GetMass() const noexcept;
};