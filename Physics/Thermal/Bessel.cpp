#include "Bessel.hpp"

#include <cmath>
#include <numbers>
#include <numeric>
#include <stdexcept>

double BesselHelp::BesselDerivative(
    std::uint32_t order,
    double x
)
{
    if (order == 0)
    {
        return -std::cyl_bessel_j(1.0, x);
    }

    double m = static_cast<double>(order);

    return 0.5 * (std::cyl_bessel_j(m - 1.0, x) - 
    std::cyl_bessel_j(m + 1.0, x));
}

//Т.к. положительные корни Бесселя через 
//элементарные функции не выражаются подберём их
//с помощью метода бисекции: 


double BesselHelp::BisectBesselDerivativeRoot(
    std::uint32_t order,
    double left,
    double right
)
{
    if (BesselDerivative(order, left) == 0.0)
    {
        return left;
    }

    if (BesselDerivative(order, right) == 0.0)
    {
        return right;
    }

    for (int i = 0; i < 100; i++)
    {
        double middle = std::midpoint(left, right);

        const double fMiddle = BesselDerivative(order, middle);

        if (fMiddle == 0 || 
            right - left < 1e-12 || 
            middle == right ||
            middle == left)
        {
            return middle;
        }

        if (std::signbit(BesselDerivative(order, left)) !=
            std::signbit(fMiddle))
        {
            right = middle;
        }
        else
        {
            left = middle;
        }
    }

    return std::midpoint(left, right);
}

std::vector<double> BesselHelp::FindRadialRoots(
    std::uint32_t order,
    std::uint32_t count
)
{
    std::vector<double> roots;
    roots.reserve(count);

    constexpr double step =
        std::numbers::pi_v<double> / 8.0;

    constexpr std::size_t maxSearchSteps = 4096;

    double left = order == 0
        ? 1.0
        : static_cast<double>(order);

    double fLeft = BesselDerivative(order, left);

    for (std::uint32_t i = 0; i < count; ++i)
    {
        bool found = false;

        for (std::size_t j = 0;
             j < maxSearchSteps;
             ++j)
        {
            const double right = left + step;
            const double fRight =
                BesselDerivative(order, right);

            if (!std::isfinite(fLeft) ||
                !std::isfinite(fRight))
            {
                throw std::runtime_error(
                    "Invalid Bessel derivative value"
                );
            }

            if (fRight == 0.0 ||
                (fLeft != 0.0 &&
                 std::signbit(fLeft) !=
                 std::signbit(fRight)))
            {
                roots.push_back(
                    BisectBesselDerivativeRoot(
                        order,
                        left,
                        right
                    )
                );

                found = true;
            }

            left = right;
            fLeft = fRight;

            if (found)
            {
                break;
            }
        }

        if (!found)
        {
            throw std::runtime_error(
                "Unable to find radial root"
            );
        }
    }

    return roots;
}