#version 410 core

const int MAX_LIGHTS = 16;

struct Light {
    vec3 position;
    int type;
    vec3 direction;
    float inner_cutoff;
    vec3 color;
    float outer_cutoff;
    vec3 attenuation;
    bool smooth_edge;
};

layout(std140) uniform LightBuffer {
    vec3 ambient;
    int light_count;
    Light lights[MAX_LIGHTS];
};

in vec3 world_position;
in vec3 world_normal;

uniform vec3 material_color;

out vec4 frag_color;

void main() {
    vec3 normal = normalize(world_normal);
    vec3 to_light = normalize(lights[0].position - world_position);
    float diffuse = max(dot(normal, to_light), 0.0);
    frag_color = vec4(diffuse * lights[0].color * material_color, 1.0);
}
