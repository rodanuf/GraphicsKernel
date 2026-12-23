
#include "ComputeShader.hpp"

ComputeShader::ComputeShader(
    const std::filesystem::path& computePath
)
    : _program(computePath)
{
}

void ComputeShader::Dispatch(
    GLuint groupsX,
    GLuint groupsY,
    GLuint groupsZ
) const
{
    _program.Bind();

    glDispatchCompute(
        groupsX,
        groupsY,
        groupsZ
    );
}

void ComputeShader::SetInt(
    const std::string& name,
    int value
)
{
    _program.SetInt(name, value);
}

void ComputeShader::SetUInt(
    const std::string& name,
    GLuint value
)
{
    _program.SetUInt(name, value);
}

void ComputeShader::SetFloat(
    const std::string& name,
    float value
)
{
    _program.SetFloat(name, value);
}
