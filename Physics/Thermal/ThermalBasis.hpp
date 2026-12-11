#pragma once

#include "ThermalMode.hpp"
#include "Bessel.hpp"
#include <cstdint>
#include <cstddef>
#include <vector>
#include <span>

struct ThermalBasisConfig 
{
    std::uint32_t angularOrders;
    std::uint32_t radialModes;
    std::uint32_t axialModes;
};

struct ThermalBasisEntry
{
    ThermalMode mode;
    double normSquared;

};

class ThermalBasis
{
private:
    double _radius;
    double _length;

    ThermalBasisConfig _config;

    std::vector<ThermalBasisEntry> _entries;

public:
    ThermalBasis(
        double radius,
        double length,
        ThermalBasisConfig config
    );

    std::span<const ThermalBasisEntry>
    GetEntries() const noexcept;

    const ThermalBasisEntry& 
    GetEntry(std::size_t index) const;

    std::size_t GetSize() const noexcept;

    double GetRadius() const noexcept;
    double GetLength() const noexcept;

    ThermalBasisConfig GetConfig() const noexcept;

private:
    void Build();

    void AddMode(
        std::uint32_t angularOrder,
        AngularType angularType,
        double radialRoot,
        std::uint32_t axialIndex);

    double CalculateNormSquared(
        const ThermalMode &mode) const;

    BesselHelp::BesselDerivative(
        std::uint32_t order,
        double x);
};