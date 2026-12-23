#pragma once

#include <Shader.hpp>

class ComputeShader
{
private:
    ShaderProgram _program;

public:
    explicit ComputeShader(
        const std::filesystem::path& computePath
    );

    void Dispatch(
        GLuint groupsX,
        GLuint groupsY = 1,
        GLuint groupsZ = 1
    ) const;

    void SetInt(
        const std::string& name,
        int value
    );

    void SetUInt(
        const std::string& name,
        GLuint value
    );

    void SetFloat(
        const std::string& name,
        float value
    );
};
