#include "MechanicalSolver.hpp"
#include <cmath>
#include <limits>

MechanicalSolver::MechanicalSolver(const PhysicalBody& body, const MeshData& mesh,
                                   unsigned radial, unsigned axial)
    : _values(body.GetThermalState().GetSize()),
      _groups((mesh.vertices.size() + 63) / 64),
      _basis(&body.GetThermalState().GetBasis())
{
    MechanicalModel model(body, mesh, radial, axial);
    _maxStep = model.maxStep;
    const auto count = mesh.vertices.size();
    const auto modes = _basis->GetSize();
    GLint64 limit = 0;
    glGetInteger64v(GL_MAX_SHADER_STORAGE_BLOCK_SIZE, &limit);
    if (modes > std::min<std::size_t>(limit / sizeof(float),
            std::numeric_limits<int>::max() / 2) / count)
        throw std::length_error("Basis matrix exceeds storage limit");

    Vec<float> matrix(count * modes);
    for (std::size_t i = 0; i < count; ++i)
    {
        const auto& p = mesh.vertices[i];
        const double r = std::hypot(double(p[0]), double(p[1]));
        const double phi = std::atan2(double(p[1]), double(p[0]));
        const double s = p[2] + _basis->GetLength() / 2;
        for (std::size_t j = 0; j < modes; ++j)
            matrix[i * modes + j] = _basis->GetEntry(j).mode.Evaluate(r, phi, s);
    }

    _points = ShaderStorageBuffer(count * sizeof(MaterialPoint), &model.points[0]);
    _springs = ShaderStorageBuffer(model.springs.get_length() * sizeof(Spring),
                                   &model.springs[0]);
    _modes = ShaderStorageBuffer(matrix.GetSpan().size_bytes(), matrix.GetData(), GL_STATIC_DRAW);
    _coefficients = ShaderStorageBuffer(modes * sizeof(float));
    _vertices = ShaderStorageBuffer(count * 4 * sizeof(float));
    _expansion.SetFloat("uReference", body.GetReferenceTemperature());
    _expansion.SetFloat("uAlpha", body.GetMaterial().GetThermalExpansion());
    Step(body.GetThermalState(), 0.0);
}

void MechanicalSolver::Dispatch(const ComputeShader& shader) const
{
    shader.Dispatch(_groups);
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
}

void MechanicalSolver::Step(const ThermalState& state, double dt, float acceleration)
{
    if (&state.GetBasis() != _basis || !std::isfinite(dt) || dt < 0 ||
        !std::isfinite(acceleration) || !(_maxStep > 0) || dt / _maxStep > 4096)
        throw std::invalid_argument("Invalid mechanical step");

    _points.BindBase(0);
    _springs.BindBase(1);
    _modes.BindBase(2);
    _coefficients.BindBase(3);
    BindMesh();

    for (std::size_t i = 0; i < state.GetSize(); ++i)
        _values[i] = state.GetCoefficient(i);
    _coefficients.Update(0, _coefficients.GetSize(), _values.GetData());
    Dispatch(_temperature);
    Dispatch(_expansion);

    const int steps = static_cast<int>(std::ceil(dt / _maxStep));
    if (steps > 0)
    {
        _forces.SetFloat("uAcceleration", acceleration);
        _integration.SetFloat("uDt", dt / steps);
        for (int i = 0; i < steps; ++i)
        {
            Dispatch(_forces);
            Dispatch(_integration);
        }
    }
    Dispatch(_meshUpdate);
}

void MechanicalSolver::BindMesh() const
{
    _vertices.BindBase(4);
}

void MechanicalSolver::Reset(const PhysicalBody& body, const MeshData& mesh,
                             unsigned radial, unsigned axial)
{
    MechanicalModel model(body, mesh, radial, axial);
    if (&body.GetThermalState().GetBasis() != _basis ||
        model.points.get_length() * sizeof(MaterialPoint) != _points.GetSize())
        throw std::invalid_argument("Invalid rod reset");
    glMemoryBarrier(GL_BUFFER_UPDATE_BARRIER_BIT);
    _points.Update(0, _points.GetSize(), &model.points[0]);
    Step(body.GetThermalState(), 0.0);
}
