#pragma once

#include "Vec.hpp"
#include <cmath>
#include <concepts>

template <std::floating_point T>
struct CylindricalCoordinates
{
    T r;
    T phi;
    T z;
};

template <std::floating_point T>
CylindricalCoordinates<T> ToCylindrical(
    const Vec<T, 3>& point
)
{
    return {
        std::hypot(point[0], point[1]),
        std::atan2(point[1], point[0]),
        point[2]
    };
}