#pragma once
#include <cstdint>

// std430: position.w = температура, velocity.w = обратная масса.
struct alignas(16) MaterialPoint
{
    float position[4]{};
    float velocity[4]{};
    float force[4]{};
    std::uint32_t first = 0;
    std::uint32_t count = 0;
    std::uint32_t padding[2]{};
};
static_assert(sizeof(MaterialPoint) == 64);
