#version 410 core

// Must match Light::MAX_COUNT.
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

uniform vec3 camera_position;
uniform vec3 material_color;
uniform float shininess;
uniform float specular_strength;

out vec4 frag_color;

void main() {
    vec3 normal = normalize(world_normal);
    vec3 to_light = normalize(lights[0].position - world_position);
    vec3 to_camera = normalize(camera_position - world_position);
    vec3 reflected = reflect(-to_light, normal);
    float diffuse = max(dot(normal, to_light), 0.0);
    float specular = 0.0;
    // No highlight on the side facing away from the light.
    if (diffuse > 0.0) {
        specular = pow(max(dot(to_camera, reflected), 0.0), shininess);
    }
    vec3 color
        = ambient * material_color
        + lights[0].color
              * (diffuse * material_color + specular_strength * specular);
    frag_color = vec4(color, 1.0);
}
