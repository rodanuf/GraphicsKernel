#version 430 core
layout(std430, binding = 4) readonly buffer Mesh { vec4 vertices[]; };
uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
out float temperature;
out vec3 position;

void main()
{
    vec4 vertex = vertices[gl_VertexID];
    temperature = vertex.w;
    position = (uModel * vec4(vertex.xyz, 1.0)).xyz;
    gl_Position = uProjection * uView * vec4(position, 1.0);
}
