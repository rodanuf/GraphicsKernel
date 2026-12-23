#include "PhysicalEngine.hpp"
#include "TimeSolver.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

std::size_t PhysicalEngine::AddBody(PhysicalBody body)
{
    if (body.GetThermalState().GetTime() != 
        _simulationTime)
    {
        throw std::invalid_argument("Body time does not match simulation time");
    }

    _bodies.append_element(std::move(body));

    return _bodies.get_length() - 1;
}

std::size_t PhysicalEngine::GetBodyCount() const noexcept
{
    return _bodies.get_length();
}

void PhysicalEngine::Step(double dt)
{
    if (!std::isfinite(dt) || dt < 0.0)
    {
        throw std::invalid_argument(
            "Invalid simulation time step"
        );
    }

    if (dt == 0.0)
    {
        return;
    }

    const double nextTime = _simulationTime + dt;

    if (!std::isfinite(nextTime))
    {
        throw std::overflow_error(
            "Simulation time overflow"
        );
    }

    for (auto& body : _bodies)
    {
        TimeSolver::Step(
            body.GetThermalState(),
            body.GetMaterial().GetThermalDiffusivity(),
            dt,
            body.GetSource()
        );
    }

    _simulationTime = nextTime;
}

const PhysicalBody& PhysicalEngine::GetBody(std::size_t index) const
{
    return _bodies[index];
}

double PhysicalEngine::GetSimulationTime() const noexcept
{
    return _simulationTime;
}