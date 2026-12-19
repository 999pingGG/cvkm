# cvkm (WIP)
A header-only math library for C. Just like cglm means "C GL math", cvkm means "C Vulkan math". The
functions are generic, meaning that you can use a single function which can operate on several different types! I hope
it will be useful for graphics and physics programming. Compiles absolutely warning-free.

## ⚠️ Warning ⚠️
**Not production ready!**
- This library is a work in WIP (pun intended), developed mainly as a way to reuse code across my projects,
shared here in case someone finds it useful.
- I will likely only implement functionality useful for a videogame made in my own way.
- If you want to contribute something and make this library more generally useful, by all means do so! I will be very grateful.

## Requirements
A C11 compiler, since the library makes heavy use of `_Generic` to simplify code and kind of achieve function
overloading. The tests are trivial to compile, but I'm using CMake here.

## Installation
Make `cvkm.h` available for inclusion by any means you want in your project.

## Available types

| Type         | Description                      |
|--------------|----------------------------------|
| `vkm_bvec2`  | 2-component vector of `int8_t`   |
| `vkm_ubvec2` | 2-component vector of `uint8_t`  |
| `vkm_svec2`  | 2-component vector of `int16_t`  |
| `vkm_usvec2` | 2-component vector of `uint16_t` |
| `vkm_ivec2`  | 2-component vector of `int32_t`  |
| `vkm_uvec2`  | 2-component vector of `uint32_t` |
| `vkm_lvec2`  | 2-component vector of `int64_t`  |
| `vkm_ulvec2` | 2-component vector of `uint64_t` |
| `vkm_vec2`   | 2-component vector of `float`    |
| `vkm_dvec2`  | 2-component vector of `double`   |
| `vkm_bvec3`  | 3-component vector of `int8_t`   |
| `vkm_ubvec3` | 3-component vector of `uint8_t`  |
| `vkm_svec3`  | 3-component vector of `int16_t`  |
| `vkm_usvec3` | 3-component vector of `uint16_t` |
| `vkm_ivec3`  | 3-component vector of `int32_t`  |
| `vkm_uvec3`  | 3-component vector of `uint32_t` |
| `vkm_lvec3`  | 3-component vector of `int64_t`  |
| `vkm_ulvec3` | 3-component vector of `uint64_t` |
| `vkm_vec3`   | 3-component vector of `float`    |
| `vkm_dvec3`  | 3-component vector of `double`   |

## Available functions
All of those are generic! Use them with any types that are valid for the operation. All parameters are pointers to
vectors and/or scalars, the `const` ones are inputs while the non-const ones are input/outputs, except when the name is
`result`; then it's only written, not read.

| Function                | Description                                                                                                              | Formula(e)                                       |
|-------------------------|--------------------------------------------------------------------------------------------------------------------------|--------------------------------------------------|
| `vkm_add(a, b, result)` | Addition.                                                                                                                | $\vec{a} + \vec{b}$                              |
| `vkm_sub(a, b, result)` | Subtraction.                                                                                                             | $\vec{a} - \vec{b}$                              |
| `vkm_mul(a, b, result)` | Multiplication. For a pair of vectors, it's the component-wise multiplication.                                           | $\vec{a} \bullet \vec{b}$<br>$\vec{v}x$          |
| `vkm_div(a, b, result)` | Division. For a pair of vectors, it's the component-wise division.                                                       | $\vec{a} \oslash \vec{b}$<br>$\frac{\vec{v}}{x}$ |
| `vkm_sqrt(x)`           | Square root of a scalar.                                                                                                 | $\sqrt{x}$                                       |
| `vkm_dot(a, b)`         | Scalar product AKA dot product.                                                                                          | $\vec{a} \cdot \vec{b}$                          |
| `vkm_cross(a, b, result)` | Vector product AKA cross product.                                                                                      | $\vec{a} \times \vec{b}$                         |
| `vkm_sqr_magnitude(v)`  | Squared magnitude of a vector. Avoids a potentially expensive square root to save performance when it's fine to do this. | $\|\vec{v}\|^2$                                  |
| `vkm_magnitude(v)`      | Magnitude of a vector.                                                                                                   | $\|\vec{v}\|$                                    |
| `vkm_normalize(v, result)` | Normalizes a floating-point vector. A zero input produces a zero vector.                                               | $\frac{\vec{v}}{\|\vec{v}\|}$                    |
| `vkm_clear(v)`          | Set all of the vector's components to 0.                                                                                 | $\vec{0}$                                        |
| `vkm_invert(v, result)` | Negate all of a signed vector's components.                                                                             | $-\vec{a}$                                       |
| `vkm_eq(a, b)`          | Returns `true` when all of the corresponding components of the vectors are equal.                                        | $\vec{a} = \vec{b}$                              |
| `vkm_lt(a, b)`          | Returns `true` when all of the corresponding first vector's components are less than the second's.                       | $\vec{a} < \vec{b}$                              |
| `vkm_gt(a, b)`          | Returns `true` when all of the corresponding first vector's components are greater than the second's.                    | $\vec{a} > \vec{b}$                              |
| `vkm_le(a, b)`          | Returns `true` when all of the corresponding first vector's components are less than or equal to the second's.           | $\vec{a} \leq \vec{b}$                           |
| `vkm_ge(a, b)`          | Returns `true` when all of the corresponding first vector's components are greater than or equal to the second's.        | $\vec{a} \geq \vec{b}$                           |

Integer `vkm_magnitude` truncates fractional lengths and caps the result at the maximum of the
component type. Signed integer `vkm_abs` also returns the type's maximum for its minimum input.
Floating-point `vkm_magnitude` and `vkm_normalize` square the components in their own type. Extreme
inputs can overflow or underflow at that step.

The axis passed to `vkm_make_rotation` or `vkm_rotate` and the quaternion passed to
`vkm_quat_to_mat4` must have finite, nonzero squared lengths. `vkm_look_at` requires distinct eye
and target points. `vkm_look_rotation` takes a normalized direction. Both need an up vector that
forms a nonzero cross product with the viewing direction.

`vkm_invert` uses single precision to invert a nonsingular `vkm_mat3` or `vkm_mat4`. Pass the same matrix as both
arguments to invert it in place. Use `vkm_mul` for same-size matrix products and
`vkm_mat3_mul_vec3` or `vkm_mat4_mul_vec4` for column vectors.

Initialize a transform with `CVKM_TRANSFORM2D_IDENTITY` or `CVKM_TRANSFORM3D_IDENTITY`.
Convert it with `vkm_transform2d_to_mat3` or `vkm_transform3d_to_mat4`. Both apply scale,
rotation and translation in that order. The 2D angle is in radians. The 3D quaternion must have
finite nonzero squared length. The corresponding `_compose(parent, child, result)` functions
produce matrices so they can represent shear. Use the matrix functions ending in
`_transform_vector` for the linear part, `_transform_point` to include translation, and
`_project_point` to also divide by the homogeneous coordinate (returns false for zero).

## [Flecs](https://www.flecs.dev/flecs/) module

This library provides the `cvkm` module, providing components useful for graphics and physics (but not the systems
themselves). Define `CVKM_ENABLE_FLECS` project-wide, define `CVKM_FLECS_IMPLEMENTATION` in **one** `.c` file before
including `cvkm.h`, then you can do `ECS_IMPORT(world, cvkm);`

The C aliases are available even when Flecs is disabled. Use the C type with
`ecs_id`, `ecs_add` and `ecs_get`. Flecs keeps the C name as the symbol and uses
PascalCase in queries. For example, `ecs_id(vkm_position3d)` identifies
`cvkm.Position3D`. It has a separate component ID from `cvkm.Vec3` despite sharing
the same representation.

| C type | Flecs name | Underlying type |
| --- | --- | --- |
| `vkm_vec3` | `Vec3` | Three floats |
| `vkm_position3d` | `Position3D` | `vkm_vec3` |
| `vkm_double_position3d` | `DoublePosition3D` | `vkm_dvec3` |
| `vkm_rotation3d` | `Rotation3D` | `vkm_versor` |
| `vkm_uniform_scale` | `Scale` | `float` |
| `vkm_scale3d` | `Scale3D` | `vkm_vec3` |
| `vkm_transform2d` | `Transform2D` | Position, angle, scale |
| `vkm_transform3d` | `Transform3D` | Position, quaternion, scale |
| `vkm_velocity3d` | `Velocity3D` | `vkm_vec3` |
| `vkm_mass` | `Mass` | `float` |
| `vkm_damping` | `Damping` | `float` |

## Testing
Do a standard CMake build to build the tests. CTest is supported.

## Known issues
Since the functions provided are actually function-like macros, there's an issue passing initializer lists with commas
as parameters, since the commas are taken as parameter separators. For example:

```c
// This won't compile.
vkm_add(&(vkm_vec2){ { 1.0f, 2.0f } }, &vec, &vec);
```

I haven't found a workaround for this that works in every case other than surrounding the offending parameter with parenthesis:

```c
vkm_add((&(vkm_vec2){ { 1.0f, 2.0f } }), &vec, &vec);
```

## Motivation
Because cglm doesn't support doubles or vecs of all int types and I thought it would be cool to use generics in C!

## Roadmap
- SIMD, anyone?
