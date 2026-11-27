# Rendering

## Objects

An `Object` has one shader program, one mesh, one material and one
transformation. Objects share meshes and textures through `shared_ptr`.

Every object gets a unique numeric ID that is never reused.

## Meshes and vertex layouts

A `Mesh` is one VBO with interleaved floats and the VAO describing it. The
constructor takes the number of floats per attribute; attribute `i` goes to
shader input location `i`.

| Data | Layout | Shaders |
| --- | --- | --- |
| Course models (sphere, plain, bushes) | position 3, normal 3 | `model.vert`, `instanced.vert` |
| Tree | position 3, normal 3 | `tree.vert`, `tree_instanced.vert` |
| Imported models | position 3, normal 3, UV 2 | `model.vert` |
| Triangle, square, clock | position 3, color 3 | `basic.vert`, `clock.vert` |
| Sun, Earth, Moon | position 3, color 3, normal 3 | `vertex_color.vert`, `basic.vert` (Sun) |
| Login, skybox cube | position 3 | `model.vert` + `constant.frag`, `skybox.vert` |

Meshes without UVs read UV (0, 0), which is fine because they use the white
texture.

## Error handling

This is a student project, so errors are not handled gracefully. Missing
files, invalid models and broken invariants stop the program through the
project's own assertions (`core::assert_that`, `core::assert_eq`,
`core::assert_ne`). They are always on and call `core::panic`, which prints
the message, the source location and a stack trace, then aborts. A shader
compile or link error also calls `core::panic` with the shader log, as
exercise 2 requires.

## Shaders

All shaders use `#version 410 core`. A `ShaderProgram` compiles a vertex and a
fragment shader from `shaders/`. Its overloaded `set` methods check that the uniform exists and do
nothing otherwise, because shaders share the material upload code but
declare only what they use.

| Shader | Use |
| --- | --- |
| `basic.vert` / `basic.frag` | Vertex colors, no lighting |
| `clock.vert` | Clock hands from vertex colors |
| `model.vert` | World position, normal (inverse transpose) and UV |
| `vertex_color.vert` | Like `model.vert`, with a color per vertex instead of UVs |
| `instanced.vert` | Like `model.vert`, with a per-instance model matrix |
| `tree.vert`, `tree_instanced.vert` | Like `model.vert` / `instanced.vert`; brown trunk, leaves in the material color |
| `constant.frag`, `lambert.frag`, `phong_simple.frag`, `phong.frag`, `blinn.frag` | The [lighting models](lighting.md) |
| `skybox.vert` / `skybox.frag` | Cubemap sky |

Each scene compiles its own programs on first use, so they observe only that
scene's camera.

## Materials and textures

A material has a color, shininess, specular strength and a texture. The
vertex shader picks the surface color and `phong.frag` multiplies it by the
texture. Usually it is the material color; `vertex_color.vert` multiplies it
by the vertex color, and the tree shaders keep the trunk brown. Untextured materials use a 1×1
white texture, so one shader handles both cases. Textures are loaded with
stb_image; model textures use mipmaps.

There is no transparency; texture alpha is ignored.

## Model import

`object::importer::load_model` reads a glTF model with Assimp. The node
hierarchy is baked into the vertices and meshes that share a material are
merged, so each model becomes one mesh. The importer takes its diffuse color
and texture, which is how Assimp reports the glTF base color. Every model in
the project is one textured triangle mesh with normals and UVs; the importer
asserts this. Imported materials use shininess 32 and specular strength 0.2.

## Instancing

`Mesh::set_instances` uploads one model matrix per instance into a second VBO.
`instanced.vert` reads it as a `mat4` at locations 3-6, with
`glVertexAttribDivisor(location, 1)` so it advances once per instance. Every
mesh is drawn with `glDrawArraysInstanced`; a mesh without instances draws one
instance. All grass is one draw call and all trees are one.

Instanced objects keep an identity `Transform`: `instanced.vert` reads only
the per-instance matrices and ignores `model_matrix`.

Instances are only rotated and scaled evenly, so `instanced.vert` transforms
normals with the model matrix itself instead of its inverse transpose.
