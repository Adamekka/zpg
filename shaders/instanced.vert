#version 410 core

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
    world_normal = transpose(inverse(mat3(instance_matrix))) * normal;
    // The instanced meshes have no UVs; they use the white texture.
    texture_uv = vec2(0.0);
    vertex_color = material_color;
    gl_Position = projection_matrix * view_matrix * world;
}
