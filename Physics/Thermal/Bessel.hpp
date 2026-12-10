#pragma once 

#include <cstdint>
#include <vector>

namespace BesselHelp
{
    double BesselDerivative(
        std::uint32_t order,
        double x
    );

    double BisectBesselDerivativeRoot(
        std::uint32_t order,
        double left,
        double right
    );

    std::vector<double> FindRadialRoots(
        std::uint32_t order,
        std::uint32_t count
    );
}