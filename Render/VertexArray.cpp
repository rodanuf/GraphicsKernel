#include "VertexArray.hpp"
#include <utility>
#include <cstdint>

VertexArray::VertexArray() 
{
    glGenVertexArrays(1, &_arrayID);
}       

VertexArray::VertexArray(VertexArray&& other) noexcept : _arrayID(std::exchange(other._arrayID, 0))
{}

VertexArray::~VertexArray()
{
    if (_arrayID != 0)
    {
        glDeleteVertexArrays(1, &_arrayID);
    }
}

VertexArray& VertexArray::operator=(VertexArray&& other) noexcept
{
    if (this != &other)
    {
        if (_arrayID != 0)
        {
            glDeleteVertexArrays(1, &_arrayID);
        }

        _arrayID = std::exchange(other._arrayID, 0);
    }

    return *this;
}

void VertexArray::Bind() const
{
    glBindVertexArray(_arrayID);
}

void VertexArray::SetIndexBuffer(const IndexBuffer& buffer)
{
    Bind();
    buffer.Bind();
}

void VertexArray::Unbind()
{
    glBindVertexArray(0);
}

void VertexArray::AddAttribute(
    const VertexBuffer& buffer,
    GLuint index,
    GLint componentCount,
    GLenum type,
    GLboolean normal,
    GLsizei stride,
    std::size_t offset
)
{
    Bind();
    buffer.Bind();

    glEnableVertexAttribArray(index);
    glVertexAttribPointer(
        index,
        componentCount,
        type,
        normal,
        stride,
        reinterpret_cast<const void*>(static_cast<std::uintptr_t>(offset))
    );
}

GLuint VertexArray::GetID() const noexcept
{
    return _arrayID;
}