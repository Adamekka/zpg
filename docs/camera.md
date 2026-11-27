# Camera

Exercises 5, 6 and 7.

- The camera stores position, yaw and pitch, and builds the view matrix with
  `glm::lookAt` and the projection with `glm::perspective`. Objects supply
  their own model matrices. Shaders receive model, view and projection
  matrices separately.
- Observer pattern: `observer::Observer<Event>` is an abstract class with
  `notify(event)`, and `observer::Subject<Event>` keeps the observer
  collection with `attach`, `detach` and `notify_all`. The camera inherits
  `Subject<Camera>` and `ShaderProgram` inherits `Observer<Camera>`. A scene
  attaches each program when it compiles it and sends it the current state.
  After every move, rotation or aspect-ratio change the camera calls
  `notify_all(*this)`, and each program's `notify` uploads `view_matrix`,
  `projection_matrix` and `camera_position`.
- Flying controls: `W`/`S` move along the full viewing direction, `A`/`D`
  strafe. Movement is scaled by frame time.
- Hold the right mouse button to look around. The cursor is not locked or
  recentered. Pitch is limited so the view never points straight up or down.
- Every frame the application sets `glViewport` and the camera's aspect ratio
  from the framebuffer size, so spheres stay round in narrow windows. A
  minimized window (zero size) is not drawn.
