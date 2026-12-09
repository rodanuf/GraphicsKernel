#pragma once

#include "Vec.hpp"
#include <vector>
#include <cstdint>

struct MeshData
{
    std::vector<Vec<float, 3>> vertices;
    std::vector<std::uint32_t> indices;
};