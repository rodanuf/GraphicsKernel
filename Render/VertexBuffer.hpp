#pragma once

#include <glad/gl.h>
#include <span>

struct Vertex
{
    float position[3];
    float color[3];
    float temperature;
};


class VertexBuffer
{
private:
    GLuint _bufferID = 0;

    GLsizeiptr _size = 0;

public:
    VertexBuffer(
        const void* data, 
        GLsizeiptr size, 
        GLenum usage = GL_STATIC_DRAW
    );
    template <typename T>
    explicit VertexBuffer(std::span<const T> data, GLenum usage = GL_STATIC_DRAW);
    VertexBuffer(const VertexBuffer& other) = delete;
    VertexBuffer(VertexBuffer&& other) noexcept;
    ~VertexBuffer();

    VertexBuffer& operator=(const VertexBuffer& other) = delete;
    VertexBuffer& operator=(VertexBuffer&& other) noexcept;

    void Bind() const;
    static void Unbind();

    GLuint GetID() const noexcept;
    GLsizeiptr GetSize() const noexcept;

};