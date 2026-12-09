#include <CylinderGenerator.hpp>

MeshData CylinderGenerator::Generate(
    float radius,
    float length,
    unsigned int radialSegments,
    unsigned int axialSegments
)
{

    if (!std::isfinite(radius) || !std::isfinite(length) ||
        radius <= 0.0f || length <= 0.0f ||
        radialSegments < 3 || axialSegments < 1)
    {
        throw std::invalid_argument("Invalid cylinder parameters");
    }

    MeshData data;

    auto &vertices = data.vertices;
    auto &indices = data.indices;


    constexpr float pi = std::numbers::pi_v<float>;

    const float dPhi = 2.0f * pi / radialSegments;
    const float dz = length / axialSegments;

    for (unsigned int i = 0; i <= axialSegments; ++i)
    {
        const float z = -length / 2.0f + i * dz;

        for (unsigned int j = 0; j < radialSegments; ++j)
        {
            const float phi = j * dPhi;

            const float x = radius * std::cos(phi);
            const float y = radius * std::sin(phi);

            vertices.push_back(Vec<float, 3>{x, y, z});
        }
    }

    for (unsigned int i = 0; i < axialSegments; ++i)
    {
        for (unsigned int j = 0; j < radialSegments; ++j)
        {
            const unsigned int next =
                (j + 1) % radialSegments;

            const std::uint32_t a = i * radialSegments + j;
            const std::uint32_t b = i * radialSegments + next;

            const std::uint32_t c = (i + 1) * radialSegments + j;
            const std::uint32_t d = (i + 1) * radialSegments + next;

            indices.push_back(a);
            indices.push_back(b);
            indices.push_back(c);

            indices.push_back(b);
            indices.push_back(d);
            indices.push_back(c);
        }
    }

    const auto bottomCenter =
        static_cast<std::uint32_t>(vertices.size());

    vertices.push_back(
        Vec<float, 3>{0.0f, 0.0f, -length / 2.0f});

    const auto topCenter =
        static_cast<std::uint32_t>(vertices.size());

    vertices.push_back(
        Vec<float, 3>{0.0f, 0.0f, length / 2.0f});

    const auto topOffset =
        axialSegments * radialSegments;

    for (unsigned int j = 0; j < radialSegments; ++j)
    {
        const auto next = (j + 1) % radialSegments;

        // Нижний торец
        indices.push_back(bottomCenter);
        indices.push_back(next);
        indices.push_back(j);

        // Верхний торец
        indices.push_back(topCenter);
        indices.push_back(topOffset + j);
        indices.push_back(topOffset + next);
    }

    return data;
}
