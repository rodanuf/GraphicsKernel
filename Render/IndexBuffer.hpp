#pragma once

#include <glad/gl.h>

class IndexBuffer
{
private:
    GLuint _bufferID = 0;
    GLsizei _count = 0;

public:
    IndexBuffer(
        const GLuint* indices,
        GLsizei count,
        GLenum usage = GL_STATIC_DRAW
    );
    IndexBuffer(const IndexBuffer& other) = delete;
    IndexBuffer(IndexBuffer&& other) noexcept;
    ~IndexBuffer();

    IndexBuffer& operator=(const IndexBuffer& other) = delete;
    IndexBuffer& operator=(IndexBuffer&& other) noexcept;

    void Bind() const;

    GLuint GetID() const noexcept;
    
    GLsizei GetCount() const noexcept;
};
