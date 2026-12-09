#pragma once

#include "MeshData.hpp"

class CylinderGenerator
{
public:
    static MeshData Generate(
        float radius,
        float length,
        unsigned int radialSegments,
        unsigned int axialSegments
    );
};