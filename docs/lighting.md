# Lighting

Exercises 6, 7 and 10.

## Lights

A scene has up to 16 lights, including the flashlight. Every frame the scene
writes them, with the scene's ambient light, into one Uniform Buffer Object
(`light::LightBuffer`). The lit fragment shaders declare the same
`layout(std140) uniform LightBuffer` block with `ambient`, `light_count` and
`lights[16]`, so all programs read one buffer instead of getting the lights
one uniform at a time.

- std140 puts every `vec3` at a multiple of 16 bytes; the 4-byte field after
  it fills the gap. `bool` takes 4 bytes. `ambient` and `light_count` take
  the first 16 bytes, and each light is 64 bytes after them. `Std140Light` and
  `Block` in `light_buffer.cpp` mirror this layout.
- OpenGL 4.1, the newest on macOS, has no `layout(binding = N)`, so each
  `ShaderProgram` connects its block to binding point 0 with
  `glUniformBlockBinding` after linking.

| Type | Uses |
| --- | --- |
| Point | position, color, attenuation |
| Directional | direction, color; no position, no attenuation |
| Spot | position, direction, color, attenuation; lights only a cone between inner and outer half-angles |

Ambient is not a property of a light. Each scene has one ambient color
(`Scene::ambient`, `I_a` in the Phong model), added once.

Attenuation applies to diffuse and specular light, not to ambient:

```text
intensity = 1 / (constant + linear * d + quadratic * d²)
```

The spot edge compares `theta`, the cosine of the angle from the spot axis,
with the cosines of the cone angles. Hard lights only `theta > outer`, the
cosine of the outer angle, and sets the intensity to 0 elsewhere. Smooth
normalizes `theta` from `<outer, inner>` to `<0, 1>` with
`clamp((theta - outer) / (inner - outer), 0, 1)`, as in lecture 9.
Attenuation applies on top.

## Lighting models

| Shader | Model |
| --- | --- |
| `constant.frag` | The material color everywhere; ignores lights. Used for markers and the login. |
| `lambert.frag` | Diffuse only, first light only |
| `phong.frag` | Ambient + diffuse + specular (reflected light), summed over all lights, with texture |
| `phong_simple.frag` | Ambient + diffuse + specular (reflected light), first light only. The Phong sphere in scene 2. |
| `blinn.frag` | Ambient + diffuse + specular (half vector), first light only |

The Phong model from lecture 9:

```text
I = I_a * r_a + Σ (I_d * r_d * max(0, cos α) + I_s * r_s * max(0, cos φ)^h)
```

In the shaders `I_a` is `ambient`, `I_d` and `I_s` are the light's `color`
times its attenuation and spot `intensity`, `r_a` and `r_d` are the surface
color, `r_s` is `specular_strength` and `h` is `shininess`:

```text
color = ambient * surface + Σ intensity * light_color * (diffuse * surface + specular_strength * specular)
```

The specular term is only added where `dot(N, L) > 0`, so the side facing
away from the light stays dark even with shininess 1 (the small sphere above
the light in scene 2).

`phong.frag` flips the normal on back faces so thin surfaces such as grass
blades are lit from either side.

## Normal matrix

`model.vert` transforms normals with `transpose(inverse(mat3(model_matrix)))`.
This keeps them perpendicular to the surface when a model is scaled unevenly
(the stretched sphere in scene 2). Lighting is computed in world space.

## Flashlight

Every scene has a spot light that follows the camera position and viewing
direction. It starts off; `F` toggles it and `G` switches between the hard and
smooth edge. Only objects drawn with `phong.frag` react to it.
