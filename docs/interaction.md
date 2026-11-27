# Object interaction

Exercises 9 and 11.

## Picking

- Every object has a unique numeric ID (see [Rendering](rendering.md#objects)).
- On a left click the scene draws all objects into depth and stencil only.
  Object `i` writes `i + 1` into the stencil buffer; 0 is the background. The
  frontmost object wins through the depth test. The scene reads the stencil
  value and depth at the clicked pixel with `glReadPixels`.
- The stencil buffer has 8 bits, so picking works with at most 255 objects
  (checked with an assert when picking).
- Picking disables multisampling so stencil and depth come from the same
  pixel. The skybox is not an object and cannot be picked.
- GLFW gives the cursor in window points from the top left; OpenGL reads
  framebuffer pixels from the bottom left. The click is converted using both
  sizes, which also handles Retina screens.
- `glm::unProject` turns the pixel and its depth into a world position,
  using the camera's view and projection matrices and the current viewport.

## Click modes

| Key | Mode | Left click |
| --- | --- | --- |
| `P` | Select | Selects an object; the title shows its ID. A moving sphere is removed. Background clears the selection. |
| `I` | Place | Puts an orange sphere on the clicked surface. |
| `M` | Path | First click: start sphere. Second click: the sphere starts moving between the two points. |

- Placed spheres are unlit so they are visible in the dark forest. Their radius
  is set per scene, and they are lifted by it so they rest on the surface.
- Pressing a mode key, including `M` again, drops an unfinished path; its
  start sphere stays.
- A moving sphere uses `LineMove` (3 seconds each way); see
  [Transformations](transformations.md#two-point-movement). It stays
  selectable at its current position.
- The title shows the result of each click with the object ID.

## Bézier control points

In scene 6, selecting a red control point turns it yellow, and holding the
arrow keys moves it along the ground. The scene's `on_update` changes the
shared point list, so the marker and Shrek's path follow.
