#include <fstream>
#include <sstream>
#include <utility>

#include "Shader.hpp"

ShaderProgram::ShaderProgram(
    const std::filesystem::path& vertexPath,
    const std::filesystem::path& fragmentPath
)
{
    std::string vertexSource = ReadShaderSource(vertexPath);
    std::string fragmentSource = ReadShaderSource(fragmentPath);

    GLuint vertexShader = 0;
    GLuint fragmentShader = 0;

    try
    {
        vertexShader = CompilerShader(GL_VERTEX_SHADER, vertexSource);
        fragmentShader = CompilerShader(GL_FRAGMENT_SHADER, fragmentSource);
        _programID = glCreateProgram();

        
    }
    catch(...)
    {
        if (_programID != 0)
        {
            glDeleteProgram(_programID);
        }

        if(vertexShader != 0)
        {
            glDeleteShader(vertexShader);
        }

        if (fragmentShader != 0)
        {
            glDeleteShader(fragmentShader);
        }

        throw;
    }

    if (_programID == 0)
    {
        throw std::runtime_error("Failed to create shader program");
    }

    glAttachShader(_programID, vertexShader);
    glAttachShader(_programID, fragmentShader);

    glLinkProgram(_programID);

    GLint success = GL_FALSE;

    glGetProgramiv(_programID, GL_LINK_STATUS, &success);

    if (success == GL_FALSE)
    {
        char infoLog[512]{};

        glGetProgramInfoLog(
            _programID, sizeof(infoLog),
            nullptr, infoLog
        );

        throw std::runtime_error(
            "Shader program linking failed: "
            + std::string(infoLog)
        );
    }

    glDetachShader(_programID, vertexShader);
    glDetachShader(_programID, fragmentShader);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);


}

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