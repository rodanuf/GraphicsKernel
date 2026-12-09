#pragma once

#include <span>
#include <glad/gl.h>
#include <MeshData.hpp>

#include "Vertex.hpp"
#include "VertexBuffer.hpp"
#include "IndexBuffer.hpp"
#include "VertexArray.hpp"

class Mesh
{
private:
    VertexBuffer _vbo;
    IndexBuffer _ebo;
    VertexArray _vao;

public:
    Mesh(
        std::span<const Vertex> vertices,
        std::span<const GLuint> indices
    );
    Mesh(const Mesh& other) = delete;
    explicit Mesh(const MeshData& data);
    Mesh(Mesh&& other) noexcept = default;

    Mesh& operator=(const Mesh& other) = delete;
    Mesh& operator=(Mesh&& other) noexcept = default;

    void Bind() const;

    GLsizei GetIndexCount() const noexcept;


};