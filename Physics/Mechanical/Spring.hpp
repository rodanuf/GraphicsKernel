#pragma once
#include <cstdint>

struct Spring
{
    std::uint32_t neighbour;
    float length;
    float stiffness;
    float expandedLength;
};
static_assert(sizeof(Spring) == 16);
