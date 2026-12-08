#include "Render.hpp"

void Renderer::Clear(
    float red,
    float green,
    float blue,
    float alpha
) const
{
    glClearColor(red, green, blue, alpha);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::Draw(
    const Mesh& mesh,
    const ShaderProgram& shader
) const
{
    shader.Bind();
    mesh.Bind();
    GLsizei indexes = mesh.GetIndexCount();
    glDrawElements(
        GL_TRIANGLES,
        mesh.GetIndexCount(),
        GL_UNSIGNED_INT,
        nullptr
    );
}