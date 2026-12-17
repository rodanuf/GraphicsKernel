#pragma once

#include <numbers>

struct RodGeometry
{
    double radius;
    double length;

    double GetVolume() const noexcept
    {
        return std::numbers::pi_v<double> 
               * radius * radius * length;
    }
};