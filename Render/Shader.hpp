#pragma once

#include <glad/gl.h>
#include <filesystem>
#include <string>
#include <Vec.hpp>
#include <Matrix.hpp>
#include <unordered_map>

class ShaderProgram
{
private:
    GLuint _programID = 0;
    std::unordered_map<std::string, GLint> _uniformLocations;

    using ShaderStage = std::pair<GLenum, std::filesystem::path>;

    explicit ShaderProgram(
        std::initializer_list<ShaderStage> stages
    );

public:
    ShaderProgram(
        const std::filesystem::path& vertexPath,
        const std::filesystem::path& fragmentPath
    );
    explicit ShaderProgram(const std::filesystem::path& computePath);
    ShaderProgram(const ShaderProgram&) = delete;
    ShaderProgram(ShaderProgram&& other) noexcept;
    ~ShaderProgram();

    ShaderProgram& operator=(const ShaderProgram&) = delete;
    ShaderProgram& operator=(ShaderProgram&& other) noexcept;

    GLint GetUniformLocation(const std::string& name);
    GLint GetProgramID() const noexcept;

    void Bind() const;
    void Unbind() const;
    void SetInt(const std::string& name, int value);
    void SetUInt(const std::string& name, GLuint value);
    void SetFloat(const std::string& name, float value);
    void SetVec3(const std::string& name, const Vec<float, 3>& value);
    void SetMat4(const std::string& name, const Matrix<float, 4, 4>& matrix);

private:
    static std::string ReadShaderSource(
        const std::filesystem::path& filePath
    );

    static GLuint CompilerShader(
        GLenum type,
        const std::string& source
    );

};