# Transformations

Exercises 3, 4, 9 and 11.

## Composite pattern

Transformations use the Composite pattern without inheritance. Leaves are
plain structs checked by the `Leaf` concept (`matrix(time) -> glm::mat4`). A
`Transform` is the composite: a list of children, where each child is a leaf
or another `Transform` (held by `shared_ptr`), stored in a `std::variant`.

Children combine like matrix multiplication: the last child applies to the
vertex first. `a * b` builds a composite that applies `b`, then `a`.
`Transform{position, rotation, scale}` scales, rotates around X, Y, Z, then
translates.

| Leaf | Kind | Matrix |
| --- | --- | --- |
| `Translate`, `Rotate`, `Scale` | static | the usual matrices; rotation angles in radians |
| `Spin` | dynamic | rotation by `radians_per_second * time` around the Y axis |
| `LineMove` | dynamic | back and forth between two points |
| `BezierMove` | dynamic | along a Bézier spline, facing the direction of travel |

Every node gets the time in seconds, so static and dynamic transformations
compose the same way. The solar system needs no update code: the Moon is
`earth_orbit * {Spin, Translate, Scale}`, sharing the Earth's orbit.

Scene code builds transformations only through these types, never from raw
matrices.

## Two-point movement

`LineMove` uses the parametric line with `t` in [0, 1]:

```text
phase = ((time - start_time) / 3) mod 2
t = phase <= 1 ? phase : 2 - phase
position = start + t * (end - start)
```

## Bézier spline

Control points 0-3 are the first cubic segment, 3-6 the second, and so on;
neighbors share an end point, so the spline is always C0. The parameter `t`
runs from 0 to the number of segments: the whole part picks the segment and the
fraction `u` is the local parameter (at the very end, the last segment with
`u = 1`). With `v = 1 - u`:

```text
B(u)  = v³ P0 + 3 v² u P1 + 3 v u² P2 + u³ P3
B'(u) = 3 v² (P1 - P0) + 6 v u (P2 - P1) + 3 u² (P3 - P2)
```

`BezierMove` goes from the first point to the last and back. The derivative
gives the direction of travel (negated on the way back). The curve lies on
the ground, so the model is only turned around Y by `atan2(x, z)`, which
points its +Z front along the curve.

Continuity at a joint `P3`:

- **C0**: the segments only share the point. The tangent can jump, so the
  curve can have a corner where the walking model turns suddenly.
- **G1**: `P3` lies on the segment between `P2` and `P4`, but not at either
  end; the tangent
  directions match, but their lengths, and so the speed, may differ.
- **C1**: `P4 = 2 P3 - P2`; direction and speed match, so the curve and the
  model's rotation are smooth.

In the initial curve of scene 6 the first joint (point 3) is C1 and the second
(point 6) is only C0 with a corner. Moving a control point can change this.
