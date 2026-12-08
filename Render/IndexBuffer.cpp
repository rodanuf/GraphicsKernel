#include "IndexBuffer.hpp"
#include <utility>

IndexBuffer::IndexBuffer(
    const GLuint* indices,
    GLsizei count,
    GLenum usage
) : _count(count)
{
    glGenBuffers(1, &_bufferID);
    glBindBuffer(GL_COPY_WRITE_BUFFER, _bufferID);
    glBufferData(
        GL_COPY_WRITE_BUFFER, 
        static_cast<GLsizeiptr>(count) * sizeof(GLuint),
        indices,
        usage
    );

    glBindBuffer(GL_COPY_WRITE_BUFFER, 0);
}

IndexBuffer::IndexBuffer(IndexBuffer&& other) noexcept
    : _bufferID(std::exchange(other._bufferID, 0)), _count(std::exchange(other._count, 0))
{}

IndexBuffer::~IndexBuffer()
{
    if (_bufferID != 0)
    {
        glDeleteBuffers(1, &_bufferID);
    }
}

IndexBuffer& IndexBuffer::operator=(IndexBuffer&& other) noexcept
{
    if (this != &other)
    {
        if (_bufferID != 0)
        {
            glDeleteBuffers(1, &_bufferID);
        }

        _bufferID = std::exchange(other._bufferID, 0);
        _count = std::exchange(other._count, 0);
    }

    return *this;
}

void IndexBuffer::Bind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _bufferID);
}

GLuint IndexBuffer::GetID() const noexcept
{
    return _bufferID;
}

GLsizei IndexBuffer::GetCount() const noexcept
{
    return _count;
}