#include <fstream>
#include <sstream>
#include <utility>
#include <vector>
#include <stdexcept>

#include "Shader.hpp"


ShaderProgram::ShaderProgram(
    std::initializer_list<ShaderStage> stages
)
{
    std::vector<GLuint> shaders;
    shaders.reserve(stages.size());

    try
    {
        _programID = glCreateProgram();

        if (_programID == 0)
        {
            throw std::runtime_error(
                "Failed to create shader program"
            );
        }

        for (const auto& [type, path] : stages)
        {
            const std::string source =
                ReadShaderSource(path);

            const GLuint shader =
                CompilerShader(type, source);

            shaders.push_back(shader);

            glAttachShader(_programID, shader);
        }

        glLinkProgram(_programID);

        GLint success = GL_FALSE;

        glGetProgramiv(
            _programID,
            GL_LINK_STATUS,
            &success
        );

        if (success == GL_FALSE)
        {
            char infoLog[512]{};

            glGetProgramInfoLog(
                _programID,
                sizeof(infoLog),
                nullptr,
                infoLog
            );

            throw std::runtime_error(
                "Shader program linking failed: " +
                std::string(infoLog)
            );
        }

        for (GLuint shader : shaders)
        {
            glDetachShader(_programID, shader);
            glDeleteShader(shader);
        }
    }
    catch (...)
    {
        if (_programID != 0)
        {
            glDeleteProgram(_programID);
            _programID = 0;
        }

        for (GLuint shader : shaders)
        {
            glDeleteShader(shader);
        }

        throw;
    }
}


ShaderProgram::ShaderProgram(
    const std::filesystem::path& vertexPath,
    const std::filesystem::path& fragmentPath
) : ShaderProgram({
    {GL_VERTEX_SHADER, vertexPath},
    {GL_FRAGMENT_SHADER, fragmentPath}
    })
{}

ShaderProgram::ShaderProgram(
    const std::filesystem::path& computePath
)
    : ShaderProgram({
        {GL_COMPUTE_SHADER, computePath}
    })
{}

ShaderProgram::ShaderProgram(ShaderProgram&& other) noexcept
    : _programID(std::exchange(other._programID, 0)), _uniformLocations(std::move(other._uniformLocations))
{
}

ShaderProgram::~ShaderProgram()
{
    if (_programID != 0)
    {
        glDeleteProgram(_programID);
    }
}

ShaderProgram& ShaderProgram::operator=(ShaderProgram&& other) noexcept
{
    if (this != &other)
    {
        if (_programID != 0)
        {
            glDeleteProgram(_programID);
        }

    _programID = std::exchange(other._programID, 0);
    _uniformLocations = std::move(other._uniformLocations);
    }

    return *this;
}

GLint ShaderProgram::GetUniformLocation(const std::string& name)
{
    auto it = _uniformLocations.find(name);
    if (it != _uniformLocations.end())
    {
        return it->second;
    }

    GLint location = glGetUniformLocation(_programID, name.c_str());
    if (location == -1)
    {
        throw std::runtime_error("Uniform '" + name + "' not found in shader program.");
    }

    _uniformLocations[name] = location;
    return location;
}

GLint ShaderProgram::GetProgramID() const noexcept
{
    return _programID;
}

void ShaderProgram::Bind() const
{
    glUseProgram(_programID);
}

void ShaderProgram::Unbind() const
{
    glUseProgram(0);
}

void ShaderProgram::SetInt(const std::string& name, int value)
{
    GLint location = GetUniformLocation(name);
    glProgramUniform1i(_programID, location, value);
}

void ShaderProgram::SetUInt(const std::string& name, GLuint value)
{
    GLint location = GetUniformLocation(name);

    glProgramUniform1ui(
        _programID,
        location,
        value
    );  
}

void ShaderProgram::SetFloat(const std::string& name, float value)
{
    GLint location = GetUniformLocation(name);
    glProgramUniform1f(_programID, location, value);
}

void ShaderProgram::SetVec3(const std::string& name, const Vec<float, 3>& value)
{
    GLint location = GetUniformLocation(name);
    glProgramUniform3f(_programID, location, value[0], value[1], value[2]);
}

void ShaderProgram::SetMat4(const std::string& name, const Matrix<float, 4, 4>& matrix)
{
    GLint location = GetUniformLocation(name);
    glProgramUniformMatrix4fv(_programID, location, 1, GL_FALSE, &matrix[0]);
}


std::string ShaderProgram::ReadShaderSource(
    const std::filesystem::path& filePath
)
{
    std::ifstream shaderFile(filePath);
    if (!shaderFile.is_open())
    {
        throw std::runtime_error("Failed to open shader file: " + filePath.string());
    }

    std::stringstream shaderStream;
    shaderStream << shaderFile.rdbuf();
    return shaderStream.str();
}

GLuint ShaderProgram::CompilerShader(
    GLenum type,
    const std::string& source
)
{
    GLuint shader = glCreateShader(type);

    if (shader == 0)
    {
        throw std::runtime_error("Failed to create shader object");
    }

    const char* sourceCStr = source.c_str();
    glShaderSource(shader, 1, &sourceCStr, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        glDeleteShader(shader);
        throw std::runtime_error("Shader compilation failed: " + std::string(infoLog));
    }

    return shader;
}