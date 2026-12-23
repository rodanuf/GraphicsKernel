#include "MechanicalModel.hpp"
#include <algorithm>
#include <cmath>
#include <set>

MechanicalModel::MechanicalModel(const PhysicalBody& body, const MeshData& mesh,
                                 unsigned int radial, unsigned int axial)
{
    const auto& vertices = mesh.vertices;
    if (radial < 4 || radial % 2 || !axial ||
        vertices.size() != std::size_t(radial) * (axial + 1) + 2)
        throw std::invalid_argument("Invalid cylinder lattice");

    // Порядок узлов совпадает с CylinderGenerator, включая центры торцов.
    dynamic_array<std::set<unsigned>> neighbours(vertices.size());
    auto connect = [&](unsigned a, unsigned b)
    {
        neighbours[a].insert(b);
        neighbours[b].insert(a);
    };
    for (unsigned i = 0; i <= axial; ++i)
    {
        for (unsigned j = 0; j < radial; ++j)
        {
            const unsigned a = i * radial + j;
            const unsigned b = i * radial + (j + 1) % radial;
            connect(a, b);
            connect(a, i * radial + (j + radial / 2) % radial);
            if (i < axial)
            {
                connect(a, a + radial);
                connect(a, b + radial);
                connect(b, a + radial);
            }
            if (i == 0) connect(a, vertices.size() - 2);
            if (i == axial) connect(a, vertices.size() - 1);
        }
    }

    const float mass = body.GetMass() / vertices.size();
    const float volume = body.GetGeometry().GetVolume();
    const float modulus = body.GetMaterial().GetYoungModulus();
    unsigned edgeCount = 0;
    for (const auto& row : neighbours) edgeCount += row.size();
    edgeCount /= 2;

    float maxStiffness = 0;
    for (unsigned i = 0; i < vertices.size(); ++i)
    {
        MaterialPoint point;
        for (int k = 0; k < 3; ++k) point.position[k] = vertices[i][k];
        // Нижний торец закреплён.
        if (i >= radial && i != vertices.size() - 2) point.velocity[3] = 1 / mass;
        point.first = springs.get_length();
        point.count = neighbours[i].size();
        float sum = 0;
        for (unsigned j : neighbours[i])
        {
            const float length = (vertices[i] - vertices[j]).GetNorm();
            if (!(length > 0)) throw std::invalid_argument("Degenerate spring");
            // k = E A / L, объём каждой связи A L = V / N.
            const float stiffness = modulus * volume / (edgeCount * length * length);
            springs.append_element({j, length, stiffness, length});
            sum += stiffness;
        }
        maxStiffness = std::max(maxStiffness, sum);
        points.append_element(point);
    }
    maxStep = 0.5f * std::sqrt(mass / maxStiffness);
}
