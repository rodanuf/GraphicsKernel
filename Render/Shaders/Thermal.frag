#version 430 core
in float temperature;
in vec3 position;
out vec4 FragColor;

void main()
{
    float t = clamp((temperature - 20.0) / 80.0, 0.0, 1.0);
    vec3 color = mix(vec3(0.04, 0.21, 0.88), vec3(0.0, 0.9, 0.94), smoothstep(0.0, 0.33, t));
    color = mix(color, vec3(1.0, 0.84, 0.07), smoothstep(0.33, 0.67, t));
    color = mix(color, vec3(1.0, 0.08, 0.02), smoothstep(0.67, 1.0, t));
    vec3 normal = normalize(cross(dFdx(position), dFdy(position)));
    float light = 0.66 + 0.34 * dot(normal, normalize(vec3(1, 2, 3)));
    FragColor = vec4(color * light, 1.0);
}
