#include "Material.hpp"

#include <cmath>
#include <stdexcept>

Material::Material(
    const MaterialProperties& properties
) : _properties(properties)
{
    Validate();
}

double Material::GetDensity() const noexcept
{
    return _properties.density;
}

double Material::GetSpecificHeat() const noexcept
{
    return _properties.specificHeat;
}

double Material::GetThermalConductivity() const noexcept
{
    return _properties.thermalConductivity;
}

double Material::GetYoungModulus() const noexcept
{
    return _properties.youngModulus;
}

double Material::GetThermalExpansion() const noexcept
{
    return _properties.thermalExpansion;
}

double Material::GetElectricalConductivity() const noexcept
{
    return _properties.electricalConductivity;
}

double Material::GetThermalDiffusivity() const noexcept
{
    return _properties.density * 
           _properties.specificHeat;
}

double Material::GetVolumetricHeatCapacity() const noexcept
{
    return _properties.thermalConductivity / GetVolumetricHeatCapacity();
}

void Material::Validate() const
{
    if(!std::isfinite(_properties.density) ||
       !std::isfinite(_properties.electricalConductivity) ||
       !std::isfinite(_properties.specificHeat) ||
       !std::isfinite(_properties.thermalConductivity) ||
       !std::isfinite(_properties.thermalExpansion) ||
       !std::isfinite(_properties.youngModulus))
    {
        throw std::logic_error("Properties must be finite");
    }

    if(_properties.density * _properties.electricalConductivity
       * _properties.specificHeat * _properties.thermalConductivity
       * _properties.thermalExpansion * _properties.youngModulus <= 0)
    {
        throw std::logic_error("Properties are negative");
    }
}