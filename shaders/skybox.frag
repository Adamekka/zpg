#version 410 core

in vec3 direction;

uniform samplerCube material_texture;

out vec4 frag_color;

void main() {
    frag_color = texture(material_texture, direction);
}
