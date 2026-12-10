#pragma once

#include "ThermalMode.hpp"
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

    void Build();

    void AddMode(
        std::uint32_t angularOrder,
        AngularType AngularType,
        double radialRoot,
        std::uint32_t axialIndex
    );

    double CalculateNormSquared(
        const ThermalMode& mode
    ) const;

    double BesselDerivative(
        std::uint32_t order,
        double x
    ) const;

public:
    ThermalBasis(
        double radius,
        double length,
        ThermalBasisConfig config
    );

    [[nodiscard]]
    std::span<const ThermalBasisEntry>
    GetEntries() const noexcept;

    [[nodiscard]]
    const ThermalBasisEntry& 
    GetEntry(std::size_t index) const;

    [[nodiscard]]
    std::size_t GetSize() const noexcept;

    [[nodiscard]]
    double GetRadius() const noexcept;

    [[nodiscrad]]
    double GetLength() const noexcept;

    [[nodiscard]]
    ThermalBasisConfig GetConfig() const noexcept;
};