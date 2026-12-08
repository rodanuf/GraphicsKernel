#include "VertexBuffer.hpp"
#include <utility>

VertexBuffer::VertexBuffer(
    const void* data,
    GLsizeiptr size,
    GLenum usage
)
    : _size(size)
{
    glGenBuffers(1, &_bufferID);
    glBindBuffer(GL_ARRAY_BUFFER, _bufferID);
    glBufferData(
        GL_ARRAY_BUFFER,
        _size,
        data,
        usage
    );
    glBindBuffer(GL_ARRAY_BUFFER, 0);

}

template <typename T>
VertexBuffer::VertexBuffer(std::span<const T> data, GLenum usage)
    : VertexBuffer(data.data(), static_cast<GLsizeiptr>(data.size_bytes()), usage)
{}


VertexBuffer::VertexBuffer(VertexBuffer&& other) noexcept
    : _bufferID(std::exchange(other._bufferID, 0))
    , _size(std::exchange(other._size, 0))
{}

VertexBuffer::~VertexBuffer()
{
    if (_bufferID != 0)
    {
        glDeleteBuffers(1, &_bufferID);
    }
}

VertexBuffer& VertexBuffer::operator=(VertexBuffer&& other) noexcept
{
    if (this != &other)
    {
        if (_bufferID != 0)
        {
            glDeleteBuffers(1, &_bufferID);
        }

        _bufferID = std::exchange(other._bufferID, 0);
        _size = std::exchange(other._size, 0);
    }

    return *this;
}

void VertexBuffer::Bind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, _bufferID);
}

void VertexBuffer::Unbind()
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

GLuint VertexBuffer::GetID() const noexcept
{
    return _bufferID;
}

GLsizeiptr VertexBuffer::GetSize() const noexcept
{
    return _size;
}