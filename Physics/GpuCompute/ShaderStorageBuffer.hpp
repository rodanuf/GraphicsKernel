#pragma once

#include <glad/gl.h>
#include <stdexcept>
#include <utility>

class ShaderStorageBuffer
{
private:
    GLuint _id = 0;
    GLsizeiptr _size = 0;

public:
    ShaderStorageBuffer() = default;
    explicit ShaderStorageBuffer(GLsizeiptr size, const void* data = nullptr,
                                 GLenum usage = GL_DYNAMIC_DRAW) : _size(size)
    {
        if (size <= 0) throw std::invalid_argument("Empty SSBO");
        glGenBuffers(1, &_id);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, _id);
        glBufferData(GL_SHADER_STORAGE_BUFFER, size, data, usage);
    }

    ~ShaderStorageBuffer()
    {
        if (_id) glDeleteBuffers(1, &_id);
    }

    ShaderStorageBuffer(const ShaderStorageBuffer&) = delete;
    ShaderStorageBuffer& operator=(const ShaderStorageBuffer&) = delete;
    ShaderStorageBuffer(ShaderStorageBuffer&& other) noexcept
        : _id(std::exchange(other._id, 0)), _size(std::exchange(other._size, 0)) {}

    ShaderStorageBuffer& operator=(ShaderStorageBuffer&& other) noexcept
    {
        std::swap(_id, other._id);
        std::swap(_size, other._size);
        return *this;
    }

    GLuint GetId() const noexcept { return _id; }
    GLsizeiptr GetSize() const noexcept { return _size; }

    void BindBase(GLuint index) const
    {
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, index, _id);
    }

    void Update(GLintptr offset, GLsizeiptr size, const void* data)
    {
        if (!data || offset < 0 || size < 0 || size > _size || offset > _size - size)
            throw std::out_of_range("Invalid SSBO update");
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, _id);
        glBufferSubData(GL_SHADER_STORAGE_BUFFER, offset, size, data);
    }
};
