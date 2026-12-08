#pragma once

#include "Mesh.hpp"
#include "Shader.hpp"

class Renderer
{
public:
    void Clear(
        float red,
        float green,
        float blue,
        float alpha = 1.0f) const;

    void Draw(
        const Mesh& mesh,
        const ShaderProgram& shader) const;
};