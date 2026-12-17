#pragma once

struct MaterialProperties
{
    double density;
    double specificHeat; 
    double thermalConductivity;
    double youngModulus;
    double thermalExpansion;
    double electricalConductivity;
};

class Material
{
private:
    MaterialProperties _properties;

public:
    Material() = default;
    explicit Material(
        const MaterialProperties& properties
    );

    double GetDensity() const noexcept;
    double GetSpecificHeat() const noexcept;
    double GetThermalConductivity() const noexcept;
    double GetYoungModulus() const noexcept;
    double GetThermalExpansion() const noexcept;
    double GetElectricalConductivity() const noexcept;
    double GetThermalDiffusivity() const noexcept;
    double GetVolumetricHeatCapacity() const noexcept;

private:
    void Validate() const;
};
