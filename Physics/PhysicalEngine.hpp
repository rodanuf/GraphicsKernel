#pragma once

#include "../Scene/PhysicalBody.hpp"
#include <dynamic_array.hpp>

class PhysicalEngine
{
private:
    dynamic_array<PhysicalBody> _bodies;

    double _simulationTime = 0.0;

public:
    PhysicalEngine() = default;

    std::size_t AddBody(PhysicalBody body);
    std::size_t GetBodyCount() const noexcept;

    void Step(double dt);

    PhysicalBody& GetBody(std::size_t index) { return _bodies[index]; }
    const PhysicalBody& GetBody(std::size_t index) const;

    double GetSimulationTime() const noexcept;

};