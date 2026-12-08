#pragma once

#include <glad/gl.h>
#include <cstddef>
#include "VertexBuffer.hpp"
#include "IndexBuffer.hpp"

class VertexArray
{
private:
    GLuint _arrayID = 0;

public:
    VertexArray();
    VertexArray(const VertexArray& other) = delete;
    VertexArray(VertexArray&& other) noexcept;
    ~VertexArray();

    VertexArray& operator=(const VertexArray& other) = delete;
    VertexArray& operator=(VertexArray&& other) noexcept;

    void Bind() const;
    void SetIndexBuffer(const IndexBuffer& buffer);
    static void Unbind();
    void AddAttribute(
        const VertexBuffer& buffer,
        GLuint index,
        GLint componentCount,
        GLenum type,
        GLboolean normalized,
        GLsizei stride,
        std::size_t offset
    );

    GLuint GetID() const noexcept;      

};