#include "Mesh.hpp"
#include <span>

Mesh::Mesh(
    std::span<const Vertex> vertices,
    std::span<const GLuint> indices)
    : _vbo(
          vertices.data(),
          static_cast<GLsizeiptr>(vertices.size_bytes())),
      _ebo(
          indices.data(),
          static_cast<GLsizei>(indices.size()))
{
    _vao.AddAttribute(
        _vbo,
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        offsetof(Vertex, position));

    _vao.SetIndexBuffer(_ebo);

    _vao.Unbind();
}

void Mesh::Bind() const
{
    _vao.Bind();
}

GLsizei Mesh::GetIndexCount() const noexcept
{
    return _ebo.GetCount();
}