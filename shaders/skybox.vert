#version 410 core

layout(location = 0) in vec3 position;

uniform mat4 view_matrix;
uniform mat4 projection_matrix;

out vec3 direction;

void main() {
    direction = position;
    // Drop translation
    vec4 clip
        = projection_matrix * mat4(mat3(view_matrix)) * vec4(position, 1.0);
    // pos.z = 1 will make it infinitely away
    gl_Position = clip.xyww;
}
