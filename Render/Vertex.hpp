#pragma once

#include "Vec.hpp"
#include <type_traits>

struct Vertex
{
    Vec<float, 3> position;
};

static_assert(std::is_standard_layout_v<Vertex>);
static_assert(sizeof(Vertex) == 3 * sizeof(float));