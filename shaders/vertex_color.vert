#version 410 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
layout(location = 2) in vec3 normal;

uniform mat4 model_matrix;
uniform mat4 view_matrix;
uniform mat4 projection_matrix;
uniform vec3 material_color;

out vec3 world_position;
out vec3 world_normal;
out vec2 texture_uv;
out vec3 vertex_color;

void main() {
    vec4 world = model_matrix * vec4(position, 1.0);
    world_position = world.xyz;
    // The inverse transpose keeps normals perpendicular to the surface even
    // when the model is scaled unevenly.
    world_normal = transpose(inverse(mat3(model_matrix))) * normal;
    // No UVs; these meshes use the white texture.
    texture_uv = vec2(0.0);
    vertex_color = material_color * color;
    gl_Position = projection_matrix * view_matrix * world;
}
