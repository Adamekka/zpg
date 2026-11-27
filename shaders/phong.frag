#version 410 core

// Must match Light::MAX_COUNT.
const int MAX_LIGHTS = 16;
// Must match Light::Type.
const int DIRECTIONAL = 1;
const int SPOT = 2;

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
in vec2 texture_uv;
in vec3 vertex_color;

uniform vec3 camera_position;
uniform float shininess;
uniform float specular_strength;
uniform sampler2D material_texture;

out vec4 frag_color;

void main() {
    vec3 surface = vertex_color * texture(material_texture, texture_uv).rgb;
    vec3 normal = normalize(world_normal);
    // Light the back of thin surfaces, such as grass blades, from their side.
    if (!gl_FrontFacing) {
        normal = -normal;
    }
    vec3 to_camera = normalize(camera_position - world_position);

    vec3 color = ambient * surface;
    for (int i = 0; i < light_count; ++i) {
        Light light = lights[i];

        // Directional
        vec3 to_light = -light.direction;

        // Attenuation
        float intensity = 1.0;
        if (light.type != DIRECTIONAL) {
            // Point or spot
            to_light = light.position - world_position;
            float d = length(to_light);
            intensity = 1.0
                      / (light.attenuation.x + light.attenuation.y * d
                         + light.attenuation.z * d * d);
        }
        to_light = normalize(to_light);

        // Spotlight
        if (light.type == SPOT) {
            float theta = dot(-to_light, light.direction);
            if (light.smooth_edge) {
                // (x - min) / (max - min)
                intensity *= clamp(
                    (theta - light.outer_cutoff)
                        / (light.inner_cutoff - light.outer_cutoff),
                    0.0,
                    1.0
                );
            } else if (theta <= light.outer_cutoff) {
                // Outside the spotlight cone
                intensity = 0.0;
            }
        }

        float diffuse = max(dot(normal, to_light), 0.0);
        float specular = 0.0;
        // No highlight on the side facing away from the light.
        if (diffuse > 0.0) {
            vec3 reflected = reflect(-to_light, normal);
            specular = pow(max(dot(to_camera, reflected), 0.0), shininess);
        }
        color += intensity * light.color
               * (diffuse * surface + specular_strength * specular);
    }
    frag_color = vec4(color, 1.0);
}
