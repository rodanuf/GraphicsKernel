#pragma once

#include "MaterialPoint.hpp"
#include "Spring.hpp"
#include <PhysicalBody.hpp>
#include <MeshData.hpp>

struct MechanicalModel
{
    dynamic_array<MaterialPoint> points;
    dynamic_array<Spring> springs;
    float maxStep = 0.0f;

    MechanicalModel(const PhysicalBody& body, const MeshData& mesh,
                    unsigned int radial, unsigned int axial);
};
