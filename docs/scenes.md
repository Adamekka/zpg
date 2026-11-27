# Scenes

Each scene grows with the exercises instead of showing one small feature.
Number keys `1` to `6` switch scenes; every scene keeps its camera and objects
when you switch away. The application starts in scene 1.

| Key | Scene | Exercises | Content |
| --- | --- | --- | --- |
| `1` | Triangle | 2, 4 | A square with a yellow corner, and two triangles with the same translation and rotation applied in opposite order. |
| `2` | Lighting | 6, 7 | Four spheres around a point light, seen from above: constant (left), Lambert (right), Phong (top), Blinn-Phong (bottom). One rotated, unevenly scaled sphere for the normal matrix. A small sphere with shininess 1 hangs between the camera and the light, so the camera sees only its unlit side, which must stay dark. |
| `3` | Solar system | 4, 6 | Sun (unlit, the point light), Earth and Moon (Phong); all three are vertex-colored models, Remilia flying around the Sun, and the login model. |
| `4` | Forest | 3, 4, 5, 7, 9, 10 | A night forest: ground, 80 randomly placed trees, 30 bushes, two clocks, the Moon, a street lamp, six fireflies and the login model. |
| `5` | Classroom | 8, 9 | Textured EB408 classroom with door, whiteboard, Touhou characters, a skybox, and the login model above the whiteboard. |
| `6` | Bézier | 11 | Shrek walks along an editable Bézier spline. Instanced grass (100,000 blades) and trees (500). |

Each scene is built by its own function in the `scene::scenes` namespace.
Scene-specific animation lives next to the scene's objects, in its
`on_update`.

## Controls

| Input | Action |
| --- | --- |
| `1`-`6` | Switch scene |
| `W` `S` `A` `D` | Fly forward, back, left, right |
| Right mouse drag | Look around (the cursor stays free) |
| `P` / `I` / `M` | Click mode: select, place a sphere, or a moving sphere path |
| Left click | Act according to the click mode |
| `F` | Flashlight on/off |
| `G` | Flashlight edge: hard or smooth |
| Arrows | Bézier: move the selected control point |
| `Escape` | Quit |

The window title shows the scene, the result of the last action, and the
common controls.

## Forest

- Trees get a random position, rotation, size and leaf color on every start.
- One mesh per tree: `tree.vert` colors the trunk brown and the leaves with
  the tree's material color, choosing by `gl_VertexID`.
- Clocks show the local time. The whole clock is one draw call; `clock.vert`
  recognizes the hands by their vertex colors. Clocks use equal scale on every
  axis so they are not deformed; negative Z turns them toward the camera.
- The lights are dim moonlight (directional), the street lamp (spot) and the
  fireflies (point). Each firefly is a weak point light with strong
  attenuation, so it lights only its surroundings. It circles a random center
  at a random speed. Unlit spheres mark the fireflies and the lamp.

## Classroom

- The door, the whiteboard and the characters share the room's transform so
  they keep its scale. The whiteboard shows the Phong lighting lecture.
- The skybox is a cube drawn last with depth test `LEQUAL`. Its vertex shader
  drops the view translation and puts the cube on the far plane.

## Bézier

- Ten control points form three cubic segments. Red spheres mark them.
- Selected control points move with the arrow keys; see
  [Object interaction](interaction.md#bézier-control-points).
- See [Transformations](transformations.md#bézier-spline) for the formulas and
  the continuity of the initial curve, and
  [Rendering](rendering.md#instancing) for instancing.

## Asset credits

The Touhou models in `models/touhou/` keep their original `license.txt` with
title, author, source and the CC BY 4.0 license. The scans are by 203Null,
Renafox, scarletfumo and Egon Brandt.
The EB408 classroom, door and whiteboard keep their original Blender files
next to the glTF versions the application loads.
