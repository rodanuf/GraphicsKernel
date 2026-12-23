#pragma once

#include "MechanicalModel.hpp"
#include <GpuCompute/ComputeShader.hpp>
#include <GpuCompute/ShaderStorageBuffer.hpp>

class MechanicalSolver
{
private:
    ComputeShader _temperature{"Physics/Shaders/Compute/Temperature.comp"};
    ComputeShader _expansion{"Physics/Shaders/Compute/ThermalExpansion.comp"};
    ComputeShader _forces{"Physics/Shaders/Compute/Forces.comp"};
    ComputeShader _integration{"Physics/Shaders/Compute/Integration.comp"};
    ComputeShader _meshUpdate{"Physics/Shaders/Compute/MeshUpdate.comp"};

    ShaderStorageBuffer _points, _springs, _modes, _coefficients, _vertices;
    Vec<float> _values;
    GLuint _groups;
    float _maxStep;
    const ThermalBasis* _basis;

    void Dispatch(const ComputeShader& shader) const;

public:
    MechanicalSolver(const PhysicalBody& body, const MeshData& mesh,
                     unsigned radial, unsigned axial);
    void Step(const ThermalState& state, double dt, float acceleration = 0);
    void Reset(const PhysicalBody& body, const MeshData& mesh, unsigned radial, unsigned axial);
    void BindMesh() const;
};
