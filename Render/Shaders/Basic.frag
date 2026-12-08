#version 430 core

in vec3 vLocalPosition;

out vec4 FragColor;

void main()
{
    vec3 color = vLocalPosition + vec3(0.5);

    FragColor = vec4(color, 1.0);
}