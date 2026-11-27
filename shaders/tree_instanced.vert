#version 410 core

const int FIRST_LEAF_VERTEX = 36444;
const vec3 TRUNK_COLOR = vec3(0.38, 0.20, 0.08);

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 3) in mat4 instance_matrix;

uniform mat4 view_matrix;
uniform mat4 projection_matrix;
uniform vec3 material_color;

out vec3 world_position;
out vec3 world_normal;
out vec2 texture_uv;
out vec3 vertex_color;

void main() {
    vec4 world = instance_matrix * vec4(position, 1.0);
    world_position = world.xyz;
    world_normal = mat3(instance_matrix) * normal;
    // No UVs; trees use the white texture.
    texture_uv = vec2(0.0);
    vertex_color
        = gl_VertexID >= FIRST_LEAF_VERTEX ? material_color : TRUNK_COLOR;
    gl_Position = projection_matrix * view_matrix * world;
}
