#pragma once
#ifndef _CVKM_H_
#define _CVKM_H_
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef CVKM_ENABLE_FLECS
#include <flecs.h>
#endif

#if !defined(CVKM_LH) && !defined(CVKM_RH)
#define CVKM_RH
#endif

#if !defined(CVKM_ZO) && !defined(CVKM_NO)
#define CVKM_ZO
#endif

#if defined(CVKM_RH)
#if defined(CVKM_ZO)
#define CVKM_RH_ZO
#else
#define CVKM_RH_NO
#endif
#else
#if defined(CVKM_ZO)
#define CVKM_LH_ZO
#else
#define CVKM_LH_NO
#endif
#endif

#define CVKM_E          2.71828182845904523536  // e
#define CVKM_LOG2E      1.44269504088896340736  // log2(e)
#define CVKM_LOG10E     0.434294481903251827651 // log10(e)
#define CVKM_LN2        0.693147180559945309417 // ln(2)
#define CVKM_LN10       2.30258509299404568402  // ln(10)
#define CVKM_PI         3.14159265358979323846  // pi
#define CVKM_PI_2       1.57079632679489661923  // pi/2
#define CVKM_PI_4       0.785398163397448309616 // pi/4
#define CVKM_1_PI       0.318309886183790671538 // 1/pi
#define CVKM_2_PI       0.636619772367581343076 // 2/pi
#define CVKM_2_SQRTPI   1.1283791670955125739   // 2/sqrt(pi)
#define CVKM_SQRT2      1.4142135623730950488   // sqrt(2)
#define CVKM_SQRT1_2    0.707106781186547524401 // 1/sqrt(2)
#define CVKM_DEG2RAD    0.01745329251994329576  // pi/180
#define CVKM_RAD2DEG    57.29577951308232087679 // 180/pi

#define CVKM_E_F          ((float)CVKM_E)
#define CVKM_LOG2E_F      ((float)CVKM_LOG2E)
#define CVKM_LOG10E_F     ((float)CVKM_LOG10E)
#define CVKM_LN2_F        ((float)CVKM_LN2)
#define CVKM_LN10_F       ((float)CVKM_LN10)
#define CVKM_PI_F         ((float)CVKM_PI)
#define CVKM_PI_2_F       ((float)CVKM_PI_2)
#define CVKM_PI_4_F       ((float)CVKM_PI_4)
#define CVKM_1_PI_F       ((float)CVKM_1_PI)
#define CVKM_2_PI_F       ((float)CVKM_2_PI)
#define CVKM_2_SQRTPI_F   ((float)CVKM_2_SQRTPI)
#define CVKM_SQRT2_F      ((float)CVKM_SQRT2)
#define CVKM_SQRT1_2_F    ((float)CVKM_SQRT1_2)
#define CVKM_DEG2RAD_F    ((float)CVKM_DEG2RAD)
#define CVKM_RAD2DEG_F    ((float)CVKM_RAD2DEG)

#ifdef __clang__
// This is left ignored because in some macros using _Generic we list both const and non-const types. Some compilers
// (clang and possibly others...?) throw a warning complaining about unreachable cases because qualifiers (const and
// others) are discarded, so we just tell them to shut up, we use the same function in both variants anyway.
#if __has_warning("-Wunreachable-code-generic-assoc")
#pragma clang diagnostic ignored "-Wunreachable-code-generic-assoc"
#endif
#endif

#if !defined(_MSC_VER) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif

#define CVKM_COMMA() ,
#define CVKM_NO_SEPARATOR()

// Each row supplies the same type information to declarations and dispatch.
#define CVKM_INT_VECTOR_TYPES_FOR_DIMENSION(apply, separator, dim, ...) \
  apply(bvec##dim, int8_t, __VA_ARGS__) separator() \
  apply(ubvec##dim, uint8_t, __VA_ARGS__) separator() \
  apply(svec##dim, int16_t, __VA_ARGS__) separator() \
  apply(usvec##dim, uint16_t, __VA_ARGS__) separator() \
  apply(ivec##dim, int32_t, __VA_ARGS__) separator() \
  apply(uvec##dim, uint32_t, __VA_ARGS__) separator() \
  apply(lvec##dim, int64_t, __VA_ARGS__) separator() \
  apply(ulvec##dim, uint64_t, __VA_ARGS__)

#define CVKM_FLOAT_VECTOR_TYPES_FOR_DIMENSION(apply, separator, dim, ...) \
  apply(vec##dim, float, __VA_ARGS__) separator() \
  apply(dvec##dim, double, __VA_ARGS__)

#define CVKM_VECTOR_TYPES_FOR_DIMENSION(apply, separator, dim, ...) \
  CVKM_INT_VECTOR_TYPES_FOR_DIMENSION(apply, separator, dim, __VA_ARGS__) separator() \
  CVKM_FLOAT_VECTOR_TYPES_FOR_DIMENSION(apply, separator, dim, __VA_ARGS__)

#define CVKM_VECTOR_TYPES(apply, separator, ...) \
  CVKM_VECTOR_TYPES_FOR_DIMENSION(apply, separator, 2, __VA_ARGS__) separator() \
  CVKM_VECTOR_TYPES_FOR_DIMENSION(apply, separator, 3, __VA_ARGS__) separator() \
  CVKM_VECTOR_TYPES_FOR_DIMENSION(apply, separator, 4, __VA_ARGS__)

#define CVKM_VECTOR_OUTPUT_ASSOC(vec_type, scalar_type, operation) \
  vkm_##vec_type*: vkm_##vec_type##_##operation

#define CVKM_VECTOR_INPUT_ASSOC(vec_type, scalar_type, operation) \
  CVKM_VECTOR_OUTPUT_ASSOC(vec_type, scalar_type, operation), \
  const vkm_##vec_type*: vkm_##vec_type##_##operation

#define CVKM_DEFINE_VEC2(prefix, type) typedef union vkm_##prefix##vec2 {\
  struct {\
    type x, y;\
  };\
  struct {\
    type r, g;\
  };\
  struct {\
    type s, t;\
  };\
  struct {\
    type u, v;\
  };\
  type raw[2];\
} vkm_##prefix##vec2

#define CVKM_DEFINE_VEC3(prefix, type) typedef union vkm_##prefix##vec3 {\
  struct {\
    type x, y, z;\
  };\
  struct {\
    type r, g, b;\
  };\
  struct {\
    type s, t, p;\
  };\
  type raw[3];\
} vkm_##prefix##vec3

#define CVKM_DEFINE_VEC4(prefix, type) typedef union vkm_##prefix##vec4 {\
  struct {\
    type x, y, z, w;\
  };\
  struct {\
    type r, g, b, a;\
  };\
  struct {\
    type s, t, p, q;\
  };\
  type raw[4];\
} vkm_##prefix##vec4

#define CVKM_DEFINE_RECT(prefix, type) typedef struct vkm_##prefix##rect {\
  type x, y, width, height;\
} vkm_##prefix##rect

CVKM_DEFINE_VEC2(b, int8_t);
CVKM_DEFINE_VEC2(ub, uint8_t);
CVKM_DEFINE_VEC2(s, int16_t);
CVKM_DEFINE_VEC2(us, uint16_t);
CVKM_DEFINE_VEC2(i, int32_t);
CVKM_DEFINE_VEC2(u, uint32_t);
CVKM_DEFINE_VEC2(l, int64_t);
CVKM_DEFINE_VEC2(ul, uint64_t);
CVKM_DEFINE_VEC2(, float);
CVKM_DEFINE_VEC2(d, double);

#define CVKM_VEC2_ZERO_INIT { { 0, 0 } }
#define CVKM_VEC3_ZERO_INIT { { 0, 0, 0 } }
#define CVKM_VEC4_ZERO_INIT { { 0, 0, 0, 0 } }

#define CVKM_VEC2_ONE_INIT { { 1, 1 } }
#define CVKM_VEC3_ONE_INIT { { 1, 1, 1 } }
#define CVKM_VEC4_ONE_INIT { { 1, 1, 1, 1 } }

#define CVKM_BVEC2_ZERO   ((vkm_bvec2)  CVKM_VEC2_ZERO_INIT)
#define CVKM_UBVEC2_ZERO  ((vkm_ubvec2) CVKM_VEC2_ZERO_INIT)
#define CVKM_SVEC2_ZERO   ((vkm_svec2)  CVKM_VEC2_ZERO_INIT)
#define CVKM_USVEC2_ZERO  ((vkm_usvec2) CVKM_VEC2_ZERO_INIT)
#define CVKM_IVEC2_ZERO   ((vkm_ivec2)  CVKM_VEC2_ZERO_INIT)
#define CVKM_UVEC2_ZERO   ((vkm_uvec2)  CVKM_VEC2_ZERO_INIT)
#define CVKM_LVEC2_ZERO   ((vkm_lvec2)  CVKM_VEC2_ZERO_INIT)
#define CVKM_ULVEC2_ZERO  ((vkm_ulvec2) CVKM_VEC2_ZERO_INIT)
#define CVKM_VEC2_ZERO    ((vkm_vec2)   CVKM_VEC2_ZERO_INIT)
#define CVKM_DVEC2_ZERO   ((vkm_dvec2)  CVKM_VEC2_ZERO_INIT)

#define CVKM_BVEC2_ONE    ((vkm_bvec2)  CVKM_VEC2_ONE_INIT)
#define CVKM_UBVEC2_ONE   ((vkm_ubvec2) CVKM_VEC2_ONE_INIT)
#define CVKM_SVEC2_ONE    ((vkm_svec2)  CVKM_VEC2_ONE_INIT)
#define CVKM_USVEC2_ONE   ((vkm_usvec2) CVKM_VEC2_ONE_INIT)
#define CVKM_IVEC2_ONE    ((vkm_ivec2)  CVKM_VEC2_ONE_INIT)
#define CVKM_UVEC2_ONE    ((vkm_uvec2)  CVKM_VEC2_ONE_INIT)
#define CVKM_LVEC2_ONE    ((vkm_lvec2)  CVKM_VEC2_ONE_INIT)
#define CVKM_ULVEC2_ONE   ((vkm_ulvec2) CVKM_VEC2_ONE_INIT)
#define CVKM_VEC2_ONE     ((vkm_vec2)   CVKM_VEC2_ONE_INIT)
#define CVKM_DVEC2_ONE    ((vkm_dvec2)  CVKM_VEC2_ONE_INIT)

#define CVKM_BVEC2_RIGHT  ((vkm_bvec2)  { { 1,    0    } })
#define CVKM_UBVEC2_RIGHT ((vkm_ubvec2) { { 1,    0    } })
#define CVKM_SVEC2_RIGHT  ((vkm_svec2)  { { 1,    0    } })
#define CVKM_USVEC2_RIGHT ((vkm_usvec2) { { 1,    0    } })
#define CVKM_IVEC2_RIGHT  ((vkm_ivec2)  { { 1,    0    } })
#define CVKM_UVEC2_RIGHT  ((vkm_uvec2)  { { 1,    0    } })
#define CVKM_LVEC2_RIGHT  ((vkm_lvec2)  { { 1,    0    } })
#define CVKM_ULVEC2_RIGHT ((vkm_ulvec2) { { 1,    0    } })
#define CVKM_VEC2_RIGHT   ((vkm_vec2)   { { 1.0f, 0.0f } })
#define CVKM_DVEC2_RIGHT  ((vkm_dvec2)  { { 1.0,  0.0f } })

#define CVKM_BVEC2_UP     ((vkm_bvec2)  { { 0,    1    } })
#define CVKM_UBVEC2_UP    ((vkm_ubvec2) { { 0,    1    } })
#define CVKM_SVEC2_UP     ((vkm_svec2)  { { 0,    1    } })
#define CVKM_USVEC2_UP    ((vkm_usvec2) { { 0,    1    } })
#define CVKM_IVEC2_UP     ((vkm_ivec2)  { { 0,    1    } })
#define CVKM_UVEC2_UP     ((vkm_uvec2)  { { 0,    1    } })
#define CVKM_LVEC2_UP     ((vkm_lvec2)  { { 0,    1    } })
#define CVKM_ULVEC2_UP    ((vkm_ulvec2) { { 0,    1    } })
#define CVKM_VEC2_UP      ((vkm_vec2)   { { 0.0f, 1.0f } })
#define CVKM_DVEC2_UP     ((vkm_dvec2)  { { 0.0,  1.0f } })

#define CVKM_BVEC2_LEFT   ((vkm_bvec2)  { { -1,    0    } })
#define CVKM_UBVEC2_LEFT  ((vkm_ubvec2) { { -1,    0    } })
#define CVKM_SVEC2_LEFT   ((vkm_svec2)  { { -1,    0    } })
#define CVKM_USVEC2_LEFT  ((vkm_usvec2) { { -1,    0    } })
#define CVKM_IVEC2_LEFT   ((vkm_ivec2)  { { -1,    0    } })
#define CVKM_UVEC2_LEFT   ((vkm_uvec2)  { { -1,    0    } })
#define CVKM_LVEC2_LEFT   ((vkm_lvec2)  { { -1,    0    } })
#define CVKM_ULVEC2_LEFT  ((vkm_ulvec2) { { -1,    0    } })
#define CVKM_VEC2_LEFT    ((vkm_vec2)   { { -1.0f, 0.0f } })
#define CVKM_DVEC2_LEFT   ((vkm_dvec2)  { { -1.0,  0.0f } })

#define CVKM_BVEC2_DOWN   ((vkm_bvec2)  { { 0,    -1    } })
#define CVKM_UBVEC2_DOWN  ((vkm_ubvec2) { { 0,    -1    } })
#define CVKM_SVEC2_DOWN   ((vkm_svec2)  { { 0,    -1    } })
#define CVKM_USVEC2_DOWN  ((vkm_usvec2) { { 0,    -1    } })
#define CVKM_IVEC2_DOWN   ((vkm_ivec2)  { { 0,    -1    } })
#define CVKM_UVEC2_DOWN   ((vkm_uvec2)  { { 0,    -1    } })
#define CVKM_LVEC2_DOWN   ((vkm_lvec2)  { { 0,    -1    } })
#define CVKM_ULVEC2_DOWN  ((vkm_ulvec2) { { 0,    -1    } })
#define CVKM_VEC2_DOWN    ((vkm_vec2)   { { 0.0f, -1.0f } })
#define CVKM_DVEC2_DOWN   ((vkm_dvec2)  { { 0.0,  -1.0f } })

CVKM_DEFINE_VEC3(b, int8_t);
CVKM_DEFINE_VEC3(ub, uint8_t);
CVKM_DEFINE_VEC3(s, int16_t);
CVKM_DEFINE_VEC3(us, uint16_t);
CVKM_DEFINE_VEC3(i, int32_t);
CVKM_DEFINE_VEC3(u, uint32_t);
CVKM_DEFINE_VEC3(l, int64_t);
CVKM_DEFINE_VEC3(ul, uint64_t);
CVKM_DEFINE_VEC3(, float);
CVKM_DEFINE_VEC3(d, double);

#define CVKM_BVEC3_ZERO   ((vkm_bvec3)  CVKM_VEC3_ZERO_INIT)
#define CVKM_UBVEC3_ZERO  ((vkm_ubvec3) CVKM_VEC3_ZERO_INIT)
#define CVKM_SVEC3_ZERO   ((vkm_svec3)  CVKM_VEC3_ZERO_INIT)
#define CVKM_USVEC3_ZERO  ((vkm_usvec3) CVKM_VEC3_ZERO_INIT)
#define CVKM_IVEC3_ZERO   ((vkm_ivec3)  CVKM_VEC3_ZERO_INIT)
#define CVKM_UVEC3_ZERO   ((vkm_uvec3)  CVKM_VEC3_ZERO_INIT)
#define CVKM_LVEC3_ZERO   ((vkm_lvec3)  CVKM_VEC3_ZERO_INIT)
#define CVKM_ULVEC3_ZERO  ((vkm_ulvec3) CVKM_VEC3_ZERO_INIT)
#define CVKM_VEC3_ZERO    ((vkm_vec3)   CVKM_VEC3_ZERO_INIT)
#define CVKM_DVEC3_ZERO   ((vkm_dvec3)  CVKM_VEC3_ZERO_INIT)

#define CVKM_BVEC3_ONE    ((vkm_bvec3)  CVKM_VEC3_ONE_INIT)
#define CVKM_UBVEC3_ONE   ((vkm_ubvec3) CVKM_VEC3_ONE_INIT)
#define CVKM_SVEC3_ONE    ((vkm_svec3)  CVKM_VEC3_ONE_INIT)
#define CVKM_USVEC3_ONE   ((vkm_usvec3) CVKM_VEC3_ONE_INIT)
#define CVKM_IVEC3_ONE    ((vkm_ivec3)  CVKM_VEC3_ONE_INIT)
#define CVKM_UVEC3_ONE    ((vkm_uvec3)  CVKM_VEC3_ONE_INIT)
#define CVKM_LVEC3_ONE    ((vkm_lvec3)  CVKM_VEC3_ONE_INIT)
#define CVKM_ULVEC3_ONE   ((vkm_ulvec3) CVKM_VEC3_ONE_INIT)
#define CVKM_VEC3_ONE     ((vkm_vec3)   CVKM_VEC3_ONE_INIT)
#define CVKM_DVEC3_ONE    ((vkm_dvec3)  CVKM_VEC3_ONE_INIT)

#define CVKM_BVEC3_RIGHT  ((vkm_bvec3)  { { 1,    0,    0    } })
#define CVKM_UBVEC3_RIGHT ((vkm_ubvec3) { { 1,    0,    0    } })
#define CVKM_SVEC3_RIGHT  ((vkm_svec3)  { { 1,    0,    0    } })
#define CVKM_USVEC3_RIGHT ((vkm_usvec3) { { 1,    0,    0    } })
#define CVKM_IVEC3_RIGHT  ((vkm_ivec3)  { { 1,    0,    0    } })
#define CVKM_UVEC3_RIGHT  ((vkm_uvec3)  { { 1,    0,    0    } })
#define CVKM_LVEC3_RIGHT  ((vkm_lvec3)  { { 1,    0,    0    } })
#define CVKM_ULVEC3_RIGHT ((vkm_ulvec3) { { 1,    0,    0    } })
#define CVKM_VEC3_RIGHT   ((vkm_vec3)   { { 1.0f, 0.0f, 0.0f } })
#define CVKM_DVEC3_RIGHT  ((vkm_dvec3)  { { 1.0,  0.0,  0.0  } })

#define CVKM_BVEC3_UP     ((vkm_bvec3)  { { 0,    1,    0    } })
#define CVKM_UBVEC3_UP    ((vkm_ubvec3) { { 0,    1,    0    } })
#define CVKM_SVEC3_UP     ((vkm_svec3)  { { 0,    1,    0    } })
#define CVKM_USVEC3_UP    ((vkm_usvec3) { { 0,    1,    0    } })
#define CVKM_IVEC3_UP     ((vkm_ivec3)  { { 0,    1,    0    } })
#define CVKM_UVEC3_UP     ((vkm_uvec3)  { { 0,    1,    0    } })
#define CVKM_LVEC3_UP     ((vkm_lvec3)  { { 0,    1,    0    } })
#define CVKM_ULVEC3_UP    ((vkm_ulvec3) { { 0,    1,    0    } })
#define CVKM_VEC3_UP      ((vkm_vec3)   { { 0.0f, 1.0f, 0.0f } })
#define CVKM_DVEC3_UP     ((vkm_dvec3)  { { 0.0,  1.0,  0.0  } })

#ifdef CVKM_LH
#define CVKM_BVEC3_FORWARD  ((vkm_bvec3)  { { 0,    0,    1    } })
#define CVKM_UBVEC3_FORWARD ((vkm_ubvec3) { { 0,    0,    1    } })
#define CVKM_SVEC3_FORWARD  ((vkm_svec3)  { { 0,    0,    1    } })
#define CVKM_USVEC3_FORWARD ((vkm_usvec3) { { 0,    0,    1    } })
#define CVKM_IVEC3_FORWARD  ((vkm_ivec3)  { { 0,    0,    1    } })
#define CVKM_UVEC3_FORWARD  ((vkm_uvec3)  { { 0,    0,    1    } })
#define CVKM_LVEC3_FORWARD  ((vkm_lvec3)  { { 0,    0,    1    } })
#define CVKM_ULVEC3_FORWARD ((vkm_ulvec3) { { 0,    0,    1    } })
#define CVKM_VEC3_FORWARD   ((vkm_vec3)   { { 0.0f, 0.0f, 1.0f } })
#define CVKM_DVEC3_FORWARD  ((vkm_dvec3)  { { 0.0,  0.0,  1.0  } })
#else
#define CVKM_BVEC3_FORWARD  ((vkm_bvec3)  { { 0,    0,    -1    } })
#define CVKM_UBVEC3_FORWARD ((vkm_ubvec3) { { 0,    0,    -1    } })
#define CVKM_SVEC3_FORWARD  ((vkm_svec3)  { { 0,    0,    -1    } })
#define CVKM_USVEC3_FORWARD ((vkm_usvec3) { { 0,    0,    -1    } })
#define CVKM_IVEC3_FORWARD  ((vkm_ivec3)  { { 0,    0,    -1    } })
#define CVKM_UVEC3_FORWARD  ((vkm_uvec3)  { { 0,    0,    -1    } })
#define CVKM_LVEC3_FORWARD  ((vkm_lvec3)  { { 0,    0,    -1    } })
#define CVKM_ULVEC3_FORWARD ((vkm_ulvec3) { { 0,    0,    -1    } })
#define CVKM_VEC3_FORWARD   ((vkm_vec3)   { { 0.0f, 0.0f, -1.0f } })
#define CVKM_DVEC3_FORWARD  ((vkm_dvec3)  { { 0.0,  0.0,  -1.0  } })
#endif

#define CVKM_BVEC3_LEFT   ((vkm_bvec3)  { { -1,    0,    0    } })
#define CVKM_UBVEC3_LEFT  ((vkm_ubvec3) { { -1,    0,    0    } })
#define CVKM_SVEC3_LEFT   ((vkm_svec3)  { { -1,    0,    0    } })
#define CVKM_USVEC3_LEFT  ((vkm_usvec3) { { -1,    0,    0    } })
#define CVKM_IVEC3_LEFT   ((vkm_ivec3)  { { -1,    0,    0    } })
#define CVKM_UVEC3_LEFT   ((vkm_uvec3)  { { -1,    0,    0    } })
#define CVKM_LVEC3_LEFT   ((vkm_lvec3)  { { -1,    0,    0    } })
#define CVKM_ULVEC3_LEFT  ((vkm_ulvec3) { { -1,    0,    0    } })
#define CVKM_VEC3_LEFT    ((vkm_vec3)   { { -1.0f, 0.0f, 0.0f } })
#define CVKM_DVEC3_LEFT   ((vkm_dvec3)  { { -1.0,  0.0,  0.0  } })

#define CVKM_BVEC3_DOWN   ((vkm_bvec3)  { { 0,    -1,    0    } })
#define CVKM_UBVEC3_DOWN  ((vkm_ubvec3) { { 0,    -1,    0    } })
#define CVKM_SVEC3_DOWN   ((vkm_svec3)  { { 0,    -1,    0    } })
#define CVKM_USVEC3_DOWN  ((vkm_usvec3) { { 0,    -1,    0    } })
#define CVKM_IVEC3_DOWN   ((vkm_ivec3)  { { 0,    -1,    0    } })
#define CVKM_UVEC3_DOWN   ((vkm_uvec3)  { { 0,    -1,    0    } })
#define CVKM_LVEC3_DOWN   ((vkm_lvec3)  { { 0,    -1,    0    } })
#define CVKM_ULVEC3_DOWN  ((vkm_ulvec3) { { 0,    -1,    0    } })
#define CVKM_VEC3_DOWN    ((vkm_vec3)   { { 0.0f, -1.0f, 0.0f } })
#define CVKM_DVEC3_DOWN   ((vkm_dvec3)  { { 0.0,  -1.0f, 0.0  } })

#ifdef CVKM_LH
#define CVKM_BVEC3_BACK   ((vkm_bvec3)  { { 0,    0,    1    } })
#define CVKM_UBVEC3_BACK  ((vkm_ubvec3) { { 0,    0,    1    } })
#define CVKM_SVEC3_BACK   ((vkm_svec3)  { { 0,    0,    1    } })
#define CVKM_USVEC3_BACK  ((vkm_usvec3) { { 0,    0,    1    } })
#define CVKM_IVEC3_BACK   ((vkm_ivec3)  { { 0,    0,    1    } })
#define CVKM_UVEC3_BACK   ((vkm_uvec3)  { { 0,    0,    1    } })
#define CVKM_LVEC3_BACK   ((vkm_lvec3)  { { 0,    0,    1    } })
#define CVKM_ULVEC3_BACK  ((vkm_ulvec3) { { 0,    0,    1    } })
#define CVKM_VEC3_BACK    ((vkm_vec3)   { { 0.0f, 0.0f, 1.0f } })
#define CVKM_DVEC3_BACK   ((vkm_dvec3)  { { 0.0,  0.0,  1.0  } })
#else
#define CVKM_BVEC3_BACK   ((vkm_bvec3)  { { 0,    0,    -1    } })
#define CVKM_UBVEC3_BACK  ((vkm_ubvec3) { { 0,    0,    -1    } })
#define CVKM_SVEC3_BACK   ((vkm_svec3)  { { 0,    0,    -1    } })
#define CVKM_USVEC3_BACK  ((vkm_usvec3) { { 0,    0,    -1    } })
#define CVKM_IVEC3_BACK   ((vkm_ivec3)  { { 0,    0,    -1    } })
#define CVKM_UVEC3_BACK   ((vkm_uvec3)  { { 0,    0,    -1    } })
#define CVKM_LVEC3_BACK   ((vkm_lvec3)  { { 0,    0,    -1    } })
#define CVKM_ULVEC3_BACK  ((vkm_ulvec3) { { 0,    0,    -1    } })
#define CVKM_VEC3_BACK    ((vkm_vec3)   { { 0.0f, 0.0f, -1.0f } })
#define CVKM_DVEC3_BACK   ((vkm_dvec3)  { { 0.0,  0.0,  -1.0  } })
#endif

CVKM_DEFINE_VEC4(b, int8_t);
CVKM_DEFINE_VEC4(ub, uint8_t);
CVKM_DEFINE_VEC4(s, int16_t);
CVKM_DEFINE_VEC4(us, uint16_t);
CVKM_DEFINE_VEC4(i, int32_t);
CVKM_DEFINE_VEC4(u, uint32_t);
CVKM_DEFINE_VEC4(l, int64_t);
CVKM_DEFINE_VEC4(ul, uint64_t);
CVKM_DEFINE_VEC4(, float);
CVKM_DEFINE_VEC4(d, double);

#define CVKM_BVEC4_ZERO   ((vkm_bvec4)  CVKM_VEC4_ZERO_INIT)
#define CVKM_UBVEC4_ZERO  ((vkm_ubvec4) CVKM_VEC4_ZERO_INIT)
#define CVKM_SVEC4_ZERO   ((vkm_svec4)  CVKM_VEC4_ZERO_INIT)
#define CVKM_USVEC4_ZERO  ((vkm_usvec4) CVKM_VEC4_ZERO_INIT)
#define CVKM_IVEC4_ZERO   ((vkm_ivec4)  CVKM_VEC4_ZERO_INIT)
#define CVKM_UVEC4_ZERO   ((vkm_uvec4)  CVKM_VEC4_ZERO_INIT)
#define CVKM_LVEC4_ZERO   ((vkm_lvec4)  CVKM_VEC4_ZERO_INIT)
#define CVKM_ULVEC4_ZERO  ((vkm_ulvec4) CVKM_VEC4_ZERO_INIT)
#define CVKM_VEC4_ZERO    ((vkm_vec4)   CVKM_VEC4_ZERO_INIT)
#define CVKM_DVEC4_ZERO   ((vkm_dvec4)  CVKM_VEC4_ZERO_INIT)

#define CVKM_BVEC4_ONE    ((vkm_bvec4)  CVKM_VEC4_ONE_INIT)
#define CVKM_UBVEC4_ONE   ((vkm_ubvec4) CVKM_VEC4_ONE_INIT)
#define CVKM_SVEC4_ONE    ((vkm_svec4)  CVKM_VEC4_ONE_INIT)
#define CVKM_USVEC4_ONE   ((vkm_usvec4) CVKM_VEC4_ONE_INIT)
#define CVKM_IVEC4_ONE    ((vkm_ivec4)  CVKM_VEC4_ONE_INIT)
#define CVKM_UVEC4_ONE    ((vkm_uvec4)  CVKM_VEC4_ONE_INIT)
#define CVKM_LVEC4_ONE    ((vkm_lvec4)  CVKM_VEC4_ONE_INIT)
#define CVKM_ULVEC4_ONE   ((vkm_ulvec4) CVKM_VEC4_ONE_INIT)
#define CVKM_VEC4_ONE     ((vkm_vec4)   CVKM_VEC4_ONE_INIT)
#define CVKM_DVEC4_ONE    ((vkm_dvec4)  CVKM_VEC4_ONE_INIT)

CVKM_DEFINE_RECT(b, int8_t);
CVKM_DEFINE_RECT(ub, uint8_t);
CVKM_DEFINE_RECT(s, int16_t);
CVKM_DEFINE_RECT(us, uint16_t);
CVKM_DEFINE_RECT(i, int32_t);
CVKM_DEFINE_RECT(u, uint32_t);
CVKM_DEFINE_RECT(l, int64_t);
CVKM_DEFINE_RECT(ul, uint64_t);
CVKM_DEFINE_RECT(, float);
CVKM_DEFINE_RECT(d, double);

typedef union vkm_quat {
  struct {
    float x, y, z, w;
  };
  float raw[4];
} vkm_quat;

typedef vkm_quat vkm_versor;

#define CVKM_QUAT_IDENTITY ((vkm_quat){ { 0.0f, 0.0f, 0.0f, 1.0f } })

typedef union vkm_mat3 {
  struct {
    float m00, m01, m02;
    float m10, m11, m12;
    float m20, m21, m22;
  };
  vkm_vec3 columns[3];
  float raw[9];
} vkm_mat3;

typedef union vkm_mat4 {
  struct {
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
  };
  vkm_vec4 columns[4];
  float raw[16];
} vkm_mat4;

typedef vkm_vec2 vkm_position2d;
typedef vkm_vec3 vkm_position3d;
typedef vkm_vec4 vkm_position4d;
typedef vkm_dvec2 vkm_double_position2d;
typedef vkm_dvec3 vkm_double_position3d;
typedef vkm_dvec4 vkm_double_position4d;
typedef float vkm_rotation2d;
typedef vkm_versor vkm_rotation3d;
typedef float vkm_uniform_scale;
typedef vkm_vec2 vkm_scale2d;
typedef vkm_vec3 vkm_scale3d;
typedef vkm_vec4 vkm_scale4d;
typedef struct vkm_transform2d {
  vkm_vec2 position;
  float rotation;
  vkm_vec2 scale;
} vkm_transform2d;

typedef struct vkm_transform3d {
  vkm_vec3 position;
  vkm_quat rotation;
  vkm_vec3 scale;
} vkm_transform3d;

#define CVKM_TRANSFORM2D_IDENTITY ((vkm_transform2d){ .scale = CVKM_VEC2_ONE_INIT })
#define CVKM_TRANSFORM3D_IDENTITY ((vkm_transform3d){ .rotation.w = 1.0f, .scale = CVKM_VEC3_ONE_INIT })
typedef vkm_vec2 vkm_velocity2d;
typedef vkm_vec3 vkm_velocity3d;
typedef vkm_vec4 vkm_velocity4d;
typedef vkm_vec2 vkm_acceleration2d;
typedef vkm_vec3 vkm_acceleration3d;
typedef vkm_vec4 vkm_acceleration4d;
typedef vkm_vec2 vkm_force2d;
typedef vkm_vec3 vkm_force3d;
typedef vkm_vec4 vkm_force4d;
typedef float vkm_mass;
typedef float vkm_damping;
typedef vkm_vec2 vkm_gravity2d;
typedef vkm_vec3 vkm_gravity3d;
typedef vkm_vec4 vkm_gravity4d;
typedef float vkm_gravity_scale;

#define CVKM_MAT3_IDENTITY_INIT { .columns = {\
  { { 1.0f, 0.0f, 0.0f } },\
  { { 0.0f, 1.0f, 0.0f } },\
  { { 0.0f, 0.0f, 1.0f } },\
} }

#define CVKM_MAT3_IDENTITY ((vkm_mat3)CVKM_MAT3_IDENTITY_INIT)

#define CVKM_MAT4_IDENTITY_INIT { .columns = {\
  { { 1.0f, 0.0f, 0.0f, 0.0f } },\
  { { 0.0f, 1.0f, 0.0f, 0.0f } },\
  { { 0.0f, 0.0f, 1.0f, 0.0f } },\
  { { 0.0f, 0.0f, 0.0f, 1.0f } },\
} }

#define CVKM_MAT4_IDENTITY ((vkm_mat4)CVKM_MAT4_IDENTITY_INIT)

// Keep small unsigned products and sums out of signed int arithmetic.
#define CVKM_UNSIGNED_OPERAND(value) _Generic((value),\
  uint8_t: (uint32_t)(value),\
  uint16_t: (uint32_t)(value),\
  default: (value)\
)

#define CVKM_VECTOR_COMPONENTS_2(apply, ...) apply(x, __VA_ARGS__) apply(y, __VA_ARGS__)
#define CVKM_VECTOR_COMPONENTS_3(apply, ...) CVKM_VECTOR_COMPONENTS_2(apply, __VA_ARGS__) apply(z, __VA_ARGS__)
#define CVKM_VECTOR_COMPONENTS_4(apply, ...) CVKM_VECTOR_COMPONENTS_3(apply, __VA_ARGS__) apply(w, __VA_ARGS__)

#define CVKM_VECTOR_FIELD(vector, member) ((vector)->member)
#define CVKM_SCALAR_FIELD(scalar, member) (scalar)

#define CVKM_ARITHMETIC_COMPONENT(member, a, b, operator, field) \
  CVKM_UNSIGNED_OPERAND((a)->member) operator field(b, member),

#define CVKM_MULADD_COMPONENT(member, a, b, result, field) \
  (result)->member += CVKM_UNSIGNED_OPERAND((a)->member) * field(b, member);

#define CVKM_VEC_OPERATION(dim, type, operation, operator) static void vkm_##type##_##operation(\
  const vkm_##type* a,\
  const vkm_##type* b,\
  vkm_##type* result\
) {\
  *result = (vkm_##type){ { CVKM_VECTOR_COMPONENTS_##dim(CVKM_ARITHMETIC_COMPONENT, a, b, operator, CVKM_VECTOR_FIELD) } };\
}

#define CVKM_VEC_SCALAR_OPERATION(dim, type, scalar_type, operation, operator) \
static void vkm_##type##_##operation##_scalar(const vkm_##type* vec, const scalar_type scalar, vkm_##type* result) {\
  *result = (vkm_##type){ {\
    CVKM_VECTOR_COMPONENTS_##dim(CVKM_ARITHMETIC_COMPONENT, vec, scalar, operator, CVKM_SCALAR_FIELD)\
  } };\
}

#define CVKM_VEC_MULADD_OPERATIONS(dim, type, scalar_type) static void vkm_##type##_muladd(\
  const vkm_##type* a,\
  const vkm_##type* b,\
  vkm_##type* result\
) {\
  CVKM_VECTOR_COMPONENTS_##dim(CVKM_MULADD_COMPONENT, a, b, result, CVKM_VECTOR_FIELD)\
}\
\
static void vkm_##type##_muladd_scalar(const vkm_##type* vector, const scalar_type scalar, vkm_##type* result) {\
  CVKM_VECTOR_COMPONENTS_##dim(CVKM_MULADD_COMPONENT, vector, scalar, result, CVKM_SCALAR_FIELD)\
}

#define CVKM_VEC_ALL_OPERATIONS(dim, vec_type, scalar_type) \
  CVKM_VEC_OPERATION(dim, vec_type, add, +)\
  CVKM_VEC_OPERATION(dim, vec_type, sub, -)\
  CVKM_VEC_OPERATION(dim, vec_type, mul, *)\
  CVKM_VEC_OPERATION(dim, vec_type, div, /)\
  CVKM_VEC_MULADD_OPERATIONS(dim, vec_type, scalar_type)\
  CVKM_VEC_SCALAR_OPERATION(dim, vec_type, scalar_type, add, +)\
  CVKM_VEC_SCALAR_OPERATION(dim, vec_type, scalar_type, sub, -)\
  CVKM_VEC_SCALAR_OPERATION(dim, vec_type, scalar_type, mul, *)\
  CVKM_VEC_SCALAR_OPERATION(dim, vec_type, scalar_type, div, /)

#define CVKM_VEC2_OPERATION(type, operation, operator) CVKM_VEC_OPERATION(2, type, operation, operator)
#define CVKM_VEC2_MULADD_OPERATIONS(type, scalar_type) CVKM_VEC_MULADD_OPERATIONS(2, type, scalar_type)
#define CVKM_VEC2_SCALAR_OPERATION(vec_type, scalar_type, operation, operator) \
  CVKM_VEC_SCALAR_OPERATION(2, vec_type, scalar_type, operation, operator)
#define CVKM_VEC2_ALL_OPERATIONS(vec_type, scalar_type) CVKM_VEC_ALL_OPERATIONS(2, vec_type, scalar_type)

#define CVKM_VEC3_OPERATION(type, operation, operator) CVKM_VEC_OPERATION(3, type, operation, operator)
#define CVKM_VEC3_MULADD_OPERATIONS(type, scalar_type) CVKM_VEC_MULADD_OPERATIONS(3, type, scalar_type)
#define CVKM_VEC3_SCALAR_OPERATION(vec_type, scalar_type, operation, operator) \
  CVKM_VEC_SCALAR_OPERATION(3, vec_type, scalar_type, operation, operator)
#define CVKM_VEC3_ALL_OPERATIONS(vec_type, scalar_type) CVKM_VEC_ALL_OPERATIONS(3, vec_type, scalar_type)

#define CVKM_VEC4_OPERATION(type, operation, operator) CVKM_VEC_OPERATION(4, type, operation, operator)
#define CVKM_VEC4_MULADD_OPERATIONS(type, scalar_type) CVKM_VEC_MULADD_OPERATIONS(4, type, scalar_type)
#define CVKM_VEC4_SCALAR_OPERATION(vec_type, scalar_type, operation, operator) \
  CVKM_VEC_SCALAR_OPERATION(4, vec_type, scalar_type, operation, operator)
#define CVKM_VEC4_ALL_OPERATIONS(vec_type, scalar_type) CVKM_VEC_ALL_OPERATIONS(4, vec_type, scalar_type)

#define CVKM_DEFINE_VECTOR_ARITHMETIC(vec_type, scalar_type, dim) CVKM_VEC_ALL_OPERATIONS(dim, vec_type, scalar_type)

CVKM_VECTOR_TYPES_FOR_DIMENSION(CVKM_DEFINE_VECTOR_ARITHMETIC, CVKM_NO_SEPARATOR, 2, 2)
CVKM_VECTOR_TYPES_FOR_DIMENSION(CVKM_DEFINE_VECTOR_ARITHMETIC, CVKM_NO_SEPARATOR, 3, 3)
CVKM_VECTOR_TYPES_FOR_DIMENSION(CVKM_DEFINE_VECTOR_ARITHMETIC, CVKM_NO_SEPARATOR, 4, 4)

static float vkm_lerpf(const float a, const float b, const float t) {
  return a + (b - a) * t;
}

static double vkm_lerp(const double a, const double b, const double t) {
  return a + (b - a) * t;
}

static uint64_t cvkm_lerp_integer(uint64_t a, uint64_t b, bool increasing, double t) {
  if (t == 1.0) {
    return b;
  }

  // Take the distance before converting, including across the signed range.
  const uint64_t distance = increasing ? b - a : a - b;
  uint64_t offset = distance / 2;
  if (t != 0.5) {
    const double weight = fabs(t);
    // Keep the usual distances in double precision and check the range before casting.
    if (distance <= (UINT64_C(1) << 53)) {
      const double scaled = (double)distance * weight;
      if (!(scaled < 0x1p64)) {
        return a;
      }
      offset = (uint64_t)scaled;
    } else {
      const long double scaled = (long double)distance * weight;
      if (!(scaled < 0x1p64L)) {
        return a;
      }
      offset = (uint64_t)scaled;
    }
  }
  return increasing == (t > 0.0) ? a + offset : a - offset;
}

static int64_t cvkm_lerp_signed_result(uint64_t value) {
  return value <= INT64_MAX ? (int64_t)value : -1 - (int64_t)(UINT64_MAX - value);
}

#define CVKM_INT_LERP_OPERATION(type, suffix) static type vkm_lerp##suffix(\
  const type a,\
  const type b,\
  const double t\
) {\
  const uint64_t value = cvkm_lerp_integer((uint64_t)a, (uint64_t)b, a < b, t);\
  return _Generic((type)0,\
    int8_t: (type)cvkm_lerp_signed_result(value),\
    int16_t: (type)cvkm_lerp_signed_result(value),\
    int32_t: (type)cvkm_lerp_signed_result(value),\
    int64_t: (type)cvkm_lerp_signed_result(value),\
    default: (type)value\
  );\
}

CVKM_INT_LERP_OPERATION(int8_t, b)
CVKM_INT_LERP_OPERATION(uint8_t, ub)
CVKM_INT_LERP_OPERATION(int16_t, s)
CVKM_INT_LERP_OPERATION(uint16_t, us)
CVKM_INT_LERP_OPERATION(int32_t, i)
CVKM_INT_LERP_OPERATION(uint32_t, u)
CVKM_INT_LERP_OPERATION(int64_t, l)
CVKM_INT_LERP_OPERATION(uint64_t, ul)

#define CVKM_LERP_SCALAR_ASSOCIATIONS(qualifier) \
  qualifier int8_t: vkm_lerpb,\
  qualifier uint8_t: vkm_lerpub,\
  qualifier int16_t: vkm_lerps,\
  qualifier uint16_t: vkm_lerpus,\
  qualifier int32_t: vkm_lerpi,\
  qualifier uint32_t: vkm_lerpu,\
  qualifier int64_t: vkm_lerpl,\
  qualifier uint64_t: vkm_lerpul,\
  qualifier float: vkm_lerpf,\
  qualifier double: vkm_lerp

#define CVKM_LERP_SCALAR(a) _Generic((a), CVKM_LERP_SCALAR_ASSOCIATIONS())

#define CVKM_LERP_COMPONENT(member, a, b, t, type) \
  CVKM_LERP_SCALAR((type)(a)->member)((a)->member, (b)->member, t),

#define CVKM_VEC_LERP_OPERATION(dim, vec_type, scalar_type, time_type) static void vkm_##vec_type##_lerp(\
  const vkm_##vec_type* a,\
  const vkm_##vec_type* b,\
  const time_type t,\
  vkm_##vec_type* result\
) {\
  *result = (vkm_##vec_type){ { CVKM_VECTOR_COMPONENTS_##dim(CVKM_LERP_COMPONENT, a, b, t, scalar_type) } };\
}

#define CVKM_VEC2_LERP_OPERATION(vec_type, scalar_type) CVKM_VEC_LERP_OPERATION(2, vec_type, scalar_type, scalar_type)
#define CVKM_VEC2_INT_LERP_OPERATION(vec_type, scalar_type) CVKM_VEC_LERP_OPERATION(2, vec_type, scalar_type, double)

#define CVKM_VEC3_LERP_OPERATION(vec_type, scalar_type) CVKM_VEC_LERP_OPERATION(3, vec_type, scalar_type, scalar_type)
#define CVKM_VEC3_INT_LERP_OPERATION(vec_type, scalar_type) CVKM_VEC_LERP_OPERATION(3, vec_type, scalar_type, double)

#define CVKM_VEC4_LERP_OPERATION(vec_type, scalar_type) CVKM_VEC_LERP_OPERATION(4, vec_type, scalar_type, scalar_type)
#define CVKM_VEC4_INT_LERP_OPERATION(vec_type, scalar_type) CVKM_VEC_LERP_OPERATION(4, vec_type, scalar_type, double)

#define CVKM_DEFINE_INTEGER_VECTOR_LERP(vec_type, scalar_type, dim) \
  CVKM_VEC_LERP_OPERATION(dim, vec_type, scalar_type, double)

#define CVKM_DEFINE_FLOAT_VECTOR_LERP(vec_type, scalar_type, dim) \
  CVKM_VEC_LERP_OPERATION(dim, vec_type, scalar_type, scalar_type)

#define CVKM_DEFINE_VECTOR_LERPS(dim) \
  CVKM_INT_VECTOR_TYPES_FOR_DIMENSION(CVKM_DEFINE_INTEGER_VECTOR_LERP, CVKM_NO_SEPARATOR, dim, dim) \
  CVKM_FLOAT_VECTOR_TYPES_FOR_DIMENSION(CVKM_DEFINE_FLOAT_VECTOR_LERP, CVKM_NO_SEPARATOR, dim, dim)

CVKM_DEFINE_VECTOR_LERPS(2)
CVKM_DEFINE_VECTOR_LERPS(3)
CVKM_DEFINE_VECTOR_LERPS(4)

#define vkm_lerp(a, ...) _Generic(a,\
  CVKM_LERP_SCALAR_ASSOCIATIONS(),\
  CVKM_LERP_SCALAR_ASSOCIATIONS(const),\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_INPUT_ASSOC, CVKM_COMMA, lerp)\
)(a, __VA_ARGS__)

static void vkm_quat_mul(const vkm_quat* p, const vkm_quat* q, vkm_quat* result) {
  *result = (vkm_quat){ {
    p->w * q->x + p->x * q->w + p->y * q->z - p->z * q->y,
    p->w * q->y - p->x * q->z + p->y * q->w + p->z * q->x,
    p->w * q->z + p->x * q->y - p->y * q->x + p->z * q->w,
    p->w * q->w - p->x * q->x - p->y * q->y - p->z * q->z,
  } };
}

#define CVKM_BASIC_OPERATIONS(vec_type, scalar_type, operation, b) vkm_##vec_type*: _Generic(b,\
  vkm_##vec_type*: vkm_##vec_type##_##operation,\
  const vkm_##vec_type*: vkm_##vec_type##_##operation,\
  scalar_type: vkm_##vec_type##_##operation##_scalar,\
  const scalar_type: vkm_##vec_type##_##operation##_scalar,\
  default: ((void)0)\
)

#define vkm_add(a, b, result) _Generic(result,\
  CVKM_VECTOR_TYPES(CVKM_BASIC_OPERATIONS, CVKM_COMMA, add, b)\
)(a, b, result)

#define vkm_sub(a, b, result) _Generic(result,\
  CVKM_VECTOR_TYPES(CVKM_BASIC_OPERATIONS, CVKM_COMMA, sub, b)\
)(a, b, result)

#define vkm_mul(a, b, result) _Generic(result,\
  CVKM_VECTOR_TYPES(CVKM_BASIC_OPERATIONS, CVKM_COMMA, mul, b),\
  vkm_mat3*: vkm_mat3_mul,\
  vkm_mat4*: vkm_mat4_mul,\
  vkm_quat*: vkm_quat_mul\
)(a, b, result)

#define vkm_div(a, b, result) _Generic(result,\
  CVKM_VECTOR_TYPES(CVKM_BASIC_OPERATIONS, CVKM_COMMA, div, b)\
)(a, b, result)

#define CVKM_MULADD_OPERATIONS(vector_type, scalar_type, b) CVKM_BASIC_OPERATIONS(vector_type, scalar_type, muladd, b)

#define vkm_muladd(a, b, result) _Generic(result,\
  CVKM_VECTOR_TYPES(CVKM_MULADD_OPERATIONS, CVKM_COMMA, b)\
)(a, b, result)

#define CVKM_SCALAR_OPERATION(operation, type, suffix) static type vkm_##operation##suffix(const type x) {\
  return (type)operation((double)x);\
}

#define CVKM_TWO_SCALAR_OPERATION(operation, type, suffix) static type vkm_##operation##suffix(\
  const type a,\
  const type b\
) {\
  return (type)operation((double)a, (double)b);\
}

static float vkm_inverse_sqrtf(const float x) {
  return 1.0f / sqrtf(x);
}

static double vkm_inverse_sqrtd(const double x) {
  return 1.0 / sqrt(x);
}

#define CVKM_MIN_OPERATION(type, suffix) static type vkm_min##suffix(const type a, const type b) {\
  return a < b ? a : b;\
}

#define CVKM_EXTREMUM_COMPONENT(member, a, b, operator) \
  (a)->member operator (b)->member ? (a)->member : (b)->member,

#define CVKM_VEC_EXTREMUM_OPERATION(dim, type, operation, operator) \
static void type##_##operation(const type* a, const type* b, type* result) {\
  *result = (type){ { CVKM_VECTOR_COMPONENTS_##dim(CVKM_EXTREMUM_COMPONENT, a, b, operator) } };\
}

#define CVKM_VEC2_MIN_OPERATION(type) CVKM_VEC_EXTREMUM_OPERATION(2, type, min, <)

#define CVKM_VEC3_MIN_OPERATION(type) CVKM_VEC_EXTREMUM_OPERATION(3, type, min, <)

#define CVKM_VEC4_MIN_OPERATION(type) CVKM_VEC_EXTREMUM_OPERATION(4, type, min, <)

#define CVKM_VEC2_SCALAR_MIN_OPERATION(type, scalar_type) static scalar_type type##_scalar_min(const type* vec) {\
  return vec->x < vec->y ? vec->x : vec->y;\
}

#define CVKM_VEC3_SCALAR_MIN_OPERATION(type, scalar_type) static scalar_type type##_scalar_min(const type* vec) {\
  const scalar_type min_xy = vec->x < vec->y ? vec->x : vec->y;\
  return min_xy < vec->z ? min_xy : vec->z;\
}

#define CVKM_VEC4_SCALAR_MIN_OPERATION(type, scalar_type) static scalar_type type##_scalar_min(const type* vec) {\
  const scalar_type min_xy = vec->x < vec->y ? vec->x : vec->y;\
  const scalar_type min_zw = vec->z < vec->w ? vec->z : vec->w;\
  return min_xy < min_zw ? min_xy : min_zw;\
}

#define CVKM_MAX_OPERATION(type, suffix) static type vkm_max##suffix(const type a, const type b) {\
  return a > b ? a : b;\
}

#define CVKM_VEC2_MAX_OPERATION(type) CVKM_VEC_EXTREMUM_OPERATION(2, type, max, >)

#define CVKM_VEC3_MAX_OPERATION(type) CVKM_VEC_EXTREMUM_OPERATION(3, type, max, >)

#define CVKM_VEC4_MAX_OPERATION(type) CVKM_VEC_EXTREMUM_OPERATION(4, type, max, >)

#define CVKM_VEC2_SCALAR_MAX_OPERATION(type, scalar_type) static scalar_type type##_scalar_max(const type* vec) {\
  return vec->x > vec->y ? vec->x : vec->y;\
}

#define CVKM_VEC3_SCALAR_MAX_OPERATION(type, scalar_type) static scalar_type type##_scalar_max(const type* vec) {\
  const scalar_type max_xy = vec->x > vec->y ? vec->x : vec->y;\
  return max_xy > vec->z ? max_xy : vec->z;\
}

#define CVKM_VEC4_SCALAR_MAX_OPERATION(type, scalar_type) static scalar_type type##_scalar_max(const type* vec) {\
  const scalar_type max_xy = vec->x > vec->y ? vec->x : vec->y;\
  const scalar_type max_zw = vec->z > vec->w ? vec->z : vec->w;\
  return max_xy > max_zw ? max_xy : max_zw;\
}

#define CVKM_CLAMP_OPERATION(type, suffix) static type vkm_clamp##suffix(\
  const type value,\
  const type min,\
  const type max\
) {\
  return vkm_min##suffix(vkm_max##suffix(value, min), max);\
}\

// The unsigned magnitude sets bit `bits` only for the minimum signed input.
#define CVKM_INTEGER_ABS_IMPL(type, bits, suffix, unsigned_type) static type vkm_abs##suffix(const type x) {\
  const unsigned_type sign_mask = (unsigned_type)0 - (unsigned_type)(x < 0);\
  const unsigned_type magnitude = ((unsigned_type)x ^ sign_mask) - sign_mask;\
  return (type)(magnitude - (magnitude >> (bits)));\
}

#define CVKM_INTEGER_ABS_OPERATION(type, bits, suffix) CVKM_INTEGER_ABS_IMPL(type, bits, suffix, uint64_t)

CVKM_SCALAR_OPERATION(sin, int8_t, b)
CVKM_SCALAR_OPERATION(sin, uint8_t, ub)
CVKM_SCALAR_OPERATION(sin, int16_t, s)
CVKM_SCALAR_OPERATION(sin, uint16_t, us)
CVKM_SCALAR_OPERATION(sin, int32_t, i)
CVKM_SCALAR_OPERATION(sin, uint32_t, ui)
CVKM_SCALAR_OPERATION(sin, int64_t, l)
CVKM_SCALAR_OPERATION(sin, uint64_t, ul)

CVKM_SCALAR_OPERATION(cos, int8_t, b)
CVKM_SCALAR_OPERATION(cos, uint8_t, ub)
CVKM_SCALAR_OPERATION(cos, int16_t, s)
CVKM_SCALAR_OPERATION(cos, uint16_t, us)
CVKM_SCALAR_OPERATION(cos, int32_t, i)
CVKM_SCALAR_OPERATION(cos, uint32_t, ui)
CVKM_SCALAR_OPERATION(cos, int64_t, l)
CVKM_SCALAR_OPERATION(cos, uint64_t, ul)

CVKM_SCALAR_OPERATION(tan, int8_t, b)
CVKM_SCALAR_OPERATION(tan, uint8_t, ub)
CVKM_SCALAR_OPERATION(tan, int16_t, s)
CVKM_SCALAR_OPERATION(tan, uint16_t, us)
CVKM_SCALAR_OPERATION(tan, int32_t, i)
CVKM_SCALAR_OPERATION(tan, uint32_t, ui)
CVKM_SCALAR_OPERATION(tan, int64_t, l)
CVKM_SCALAR_OPERATION(tan, uint64_t, ul)

CVKM_SCALAR_OPERATION(asin, int8_t, b)
CVKM_SCALAR_OPERATION(asin, uint8_t, ub)
CVKM_SCALAR_OPERATION(asin, int16_t, s)
CVKM_SCALAR_OPERATION(asin, uint16_t, us)
CVKM_SCALAR_OPERATION(asin, int32_t, i)
CVKM_SCALAR_OPERATION(asin, uint32_t, ui)
CVKM_SCALAR_OPERATION(asin, int64_t, l)
CVKM_SCALAR_OPERATION(asin, uint64_t, ul)

CVKM_SCALAR_OPERATION(acos, int8_t, b)
CVKM_SCALAR_OPERATION(acos, uint8_t, ub)
CVKM_SCALAR_OPERATION(acos, int16_t, s)
CVKM_SCALAR_OPERATION(acos, uint16_t, us)
CVKM_SCALAR_OPERATION(acos, int32_t, i)
CVKM_SCALAR_OPERATION(acos, uint32_t, ui)
CVKM_SCALAR_OPERATION(acos, int64_t, l)
CVKM_SCALAR_OPERATION(acos, uint64_t, ul)

CVKM_SCALAR_OPERATION(atan, int8_t, b)
CVKM_SCALAR_OPERATION(atan, uint8_t, ub)
CVKM_SCALAR_OPERATION(atan, int16_t, s)
CVKM_SCALAR_OPERATION(atan, uint16_t, us)
CVKM_SCALAR_OPERATION(atan, int32_t, i)
CVKM_SCALAR_OPERATION(atan, uint32_t, ui)
CVKM_SCALAR_OPERATION(atan, int64_t, l)
CVKM_SCALAR_OPERATION(atan, uint64_t, ul)

CVKM_TWO_SCALAR_OPERATION(atan2, int8_t, b)
CVKM_TWO_SCALAR_OPERATION(atan2, uint8_t, ub)
CVKM_TWO_SCALAR_OPERATION(atan2, int16_t, s)
CVKM_TWO_SCALAR_OPERATION(atan2, uint16_t, us)
CVKM_TWO_SCALAR_OPERATION(atan2, int32_t, i)
CVKM_TWO_SCALAR_OPERATION(atan2, uint32_t, ui)
CVKM_TWO_SCALAR_OPERATION(atan2, int64_t, l)
CVKM_TWO_SCALAR_OPERATION(atan2, uint64_t, ul)

CVKM_SCALAR_OPERATION(sqrt, int8_t, b)
CVKM_SCALAR_OPERATION(sqrt, uint8_t, ub)
CVKM_SCALAR_OPERATION(sqrt, int16_t, s)
CVKM_SCALAR_OPERATION(sqrt, uint16_t, us)
CVKM_SCALAR_OPERATION(sqrt, int32_t, i)
CVKM_SCALAR_OPERATION(sqrt, uint32_t, ui)
CVKM_SCALAR_OPERATION(sqrt, int64_t, l)
CVKM_SCALAR_OPERATION(sqrt, uint64_t, ul)

CVKM_TWO_SCALAR_OPERATION(pow, int8_t, b)
CVKM_TWO_SCALAR_OPERATION(pow, uint8_t, ub)
CVKM_TWO_SCALAR_OPERATION(pow, int16_t, s)
CVKM_TWO_SCALAR_OPERATION(pow, uint16_t, us)
CVKM_TWO_SCALAR_OPERATION(pow, int32_t, i)
CVKM_TWO_SCALAR_OPERATION(pow, uint32_t, ui)
CVKM_TWO_SCALAR_OPERATION(pow, int64_t, l)
CVKM_TWO_SCALAR_OPERATION(pow, uint64_t, ul)

CVKM_MIN_OPERATION(int8_t, b)
CVKM_MIN_OPERATION(uint8_t, ub)
CVKM_MIN_OPERATION(int16_t, s)
CVKM_MIN_OPERATION(uint16_t, us)
CVKM_MIN_OPERATION(int32_t, i)
CVKM_MIN_OPERATION(uint32_t, ui)
CVKM_MIN_OPERATION(int64_t, l)
CVKM_MIN_OPERATION(uint64_t, ul)
CVKM_MIN_OPERATION(float, f)
CVKM_MIN_OPERATION(double,)

CVKM_MAX_OPERATION(int8_t, b)
CVKM_MAX_OPERATION(uint8_t, ub)
CVKM_MAX_OPERATION(int16_t, s)
CVKM_MAX_OPERATION(uint16_t, us)
CVKM_MAX_OPERATION(int32_t, i)
CVKM_MAX_OPERATION(uint32_t, ui)
CVKM_MAX_OPERATION(int64_t, l)
CVKM_MAX_OPERATION(uint64_t, ul)
CVKM_MAX_OPERATION(float, f)
CVKM_MAX_OPERATION(double,)

#define CVKM_DEFINE_VECTOR_EXTREMA(vec_type, scalar_type, dim) \
  CVKM_VEC##dim##_MIN_OPERATION(vkm_##vec_type) \
  CVKM_VEC##dim##_MAX_OPERATION(vkm_##vec_type) \
  CVKM_VEC##dim##_SCALAR_MIN_OPERATION(vkm_##vec_type, scalar_type) \
  CVKM_VEC##dim##_SCALAR_MAX_OPERATION(vkm_##vec_type, scalar_type)

CVKM_VECTOR_TYPES_FOR_DIMENSION(CVKM_DEFINE_VECTOR_EXTREMA, CVKM_NO_SEPARATOR, 2, 2)
CVKM_VECTOR_TYPES_FOR_DIMENSION(CVKM_DEFINE_VECTOR_EXTREMA, CVKM_NO_SEPARATOR, 3, 3)
CVKM_VECTOR_TYPES_FOR_DIMENSION(CVKM_DEFINE_VECTOR_EXTREMA, CVKM_NO_SEPARATOR, 4, 4)
CVKM_DEFINE_VECTOR_EXTREMA(quat, float, 4)

CVKM_CLAMP_OPERATION(int8_t, b)
CVKM_CLAMP_OPERATION(uint8_t, ub)
CVKM_CLAMP_OPERATION(int16_t, s)
CVKM_CLAMP_OPERATION(uint16_t, us)
CVKM_CLAMP_OPERATION(int32_t, i)
CVKM_CLAMP_OPERATION(uint32_t, ui)
CVKM_CLAMP_OPERATION(int64_t, l)
CVKM_CLAMP_OPERATION(uint64_t, ul)
CVKM_CLAMP_OPERATION(float, f)
CVKM_CLAMP_OPERATION(double, )

CVKM_INTEGER_ABS_IMPL(int8_t, 7, b, uint32_t)
CVKM_INTEGER_ABS_IMPL(int16_t, 15, s, uint32_t)
CVKM_INTEGER_ABS_IMPL(int32_t, 31, i, uint32_t)
CVKM_INTEGER_ABS_OPERATION(int64_t, 63, l)
#define cvkm_absf fabsf
#define cvkm_abs fabs

#define vkm_sin(x) _Generic(x,\
  int8_t: vkm_sinb,\
  uint8_t: vkm_sinub,\
  int16_t: vkm_sins,\
  uint16_t: vkm_sinus,\
  int32_t: vkm_sini,\
  uint32_t: vkm_sinui,\
  int64_t: vkm_sinl,\
  uint64_t: vkm_sinul,\
  float: sinf,\
  double: sin,\
  const int8_t: vkm_sinb,\
  const uint8_t: vkm_sinub,\
  const int16_t: vkm_sins,\
  const uint16_t: vkm_sinus,\
  const int32_t: vkm_sini,\
  const uint32_t: vkm_sinui,\
  const int64_t: vkm_sinl,\
  const uint64_t: vkm_sinul,\
  const float: sinf,\
  const double: sin\
)(x)

#define vkm_cos(x) _Generic(x,\
  int8_t: vkm_cosb,\
  uint8_t: vkm_cosub,\
  int16_t: vkm_coss,\
  uint16_t: vkm_cosus,\
  int32_t: vkm_cosi,\
  uint32_t: vkm_cosui,\
  int64_t: vkm_cosl,\
  uint64_t: vkm_cosul,\
  float: cosf,\
  double: cos,\
  const int8_t: vkm_cosb,\
  const uint8_t: vkm_cosub,\
  const int16_t: vkm_coss,\
  const uint16_t: vkm_cosus,\
  const int32_t: vkm_cosi,\
  const uint32_t: vkm_cosui,\
  const int64_t: vkm_cosl,\
  const uint64_t: vkm_cosul,\
  const float: cosf,\
  const double: cos\
)(x)

#define vkm_tan(x) _Generic(x,\
  int8_t: vkm_tanb,\
  uint8_t: vkm_tanub,\
  int16_t: vkm_tans,\
  uint16_t: vkm_tanus,\
  int32_t: vkm_tani,\
  uint32_t: vkm_tanui,\
  int64_t: vkm_tanl,\
  uint64_t: vkm_tanul,\
  float: tanf,\
  double: tan,\
  const int8_t: vkm_tanb,\
  const uint8_t: vkm_tanub,\
  const int16_t: vkm_tans,\
  const uint16_t: vkm_tanus,\
  const int32_t: vkm_tani,\
  const uint32_t: vkm_tanui,\
  const int64_t: vkm_tanl,\
  const uint64_t: vkm_tanul,\
  const float: tanf,\
  const double: tan\
)(x)

#define vkm_asin(x) _Generic(x,\
  int8_t: vkm_asinb,\
  uint8_t: vkm_asinub,\
  int16_t: vkm_asins,\
  uint16_t: vkm_asinus,\
  int32_t: vkm_asini,\
  uint32_t: vkm_asinui,\
  int64_t: vkm_asinl,\
  uint64_t: vkm_asinul,\
  float: asinf,\
  double: asin,\
  const int8_t: vkm_asinb,\
  const uint8_t: vkm_asinub,\
  const int16_t: vkm_asins,\
  const uint16_t: vkm_asinus,\
  const int32_t: vkm_asini,\
  const uint32_t: vkm_asinui,\
  const int64_t: vkm_asinl,\
  const uint64_t: vkm_asinul,\
  const float: asinf,\
  const double: asin\
)(x)

#define vkm_acos(x) _Generic(x,\
  int8_t: vkm_acosb,\
  uint8_t: vkm_acosub,\
  int16_t: vkm_acoss,\
  uint16_t: vkm_acosus,\
  int32_t: vkm_acosi,\
  uint32_t: vkm_acosui,\
  int64_t: vkm_acosl,\
  uint64_t: vkm_acosul,\
  float: acosf,\
  double: acos,\
  const int8_t: vkm_acosb,\
  const uint8_t: vkm_acosub,\
  const int16_t: vkm_acoss,\
  const uint16_t: vkm_acosus,\
  const int32_t: vkm_acosi,\
  const uint32_t: vkm_acosui,\
  const int64_t: vkm_acosl,\
  const uint64_t: vkm_acosul,\
  const float: acosf,\
  const double: acos\
)(x)

#define vkm_atan(x) _Generic(x,\
  int8_t: vkm_atanb,\
  uint8_t: vkm_atanub,\
  int16_t: vkm_atans,\
  uint16_t: vkm_atanus,\
  int32_t: vkm_atani,\
  uint32_t: vkm_atanui,\
  int64_t: vkm_atanl,\
  uint64_t: vkm_atanul,\
  float: atanf,\
  double: atan,\
  const int8_t: vkm_atanb,\
  const uint8_t: vkm_atanub,\
  const int16_t: vkm_atans,\
  const uint16_t: vkm_atanus,\
  const int32_t: vkm_atani,\
  const uint32_t: vkm_atanui,\
  const int64_t: vkm_atanl,\
  const uint64_t: vkm_atanul,\
  const float: atanf,\
  const double: atan\
)(x)

#define vkm_atan2(a, ...) _Generic(a,\
  int8_t: vkm_atan2b,\
  uint8_t: vkm_atan2ub,\
  int16_t: vkm_atan2s,\
  uint16_t: vkm_atan2us,\
  int32_t: vkm_atan2i,\
  uint32_t: vkm_atan2ui,\
  int64_t: vkm_atan2l,\
  uint64_t: vkm_atan2ul,\
  float: atan2f,\
  double: atan2,\
  const int8_t: vkm_atan2b,\
  const uint8_t: vkm_atan2ub,\
  const int16_t: vkm_atan2s,\
  const uint16_t: vkm_atan2us,\
  const int32_t: vkm_atan2i,\
  const uint32_t: vkm_atan2ui,\
  const int64_t: vkm_atan2l,\
  const uint64_t: vkm_atan2ul,\
  const float: atan2f,\
  const double: atan2\
)(a, __VA_ARGS__)

#define vkm_sqrt(x) _Generic(x,\
  int8_t: vkm_sqrtb,\
  uint8_t: vkm_sqrtub,\
  int16_t: vkm_sqrts,\
  uint16_t: vkm_sqrtus,\
  int32_t: vkm_sqrti,\
  uint32_t: vkm_sqrtui,\
  int64_t: vkm_sqrtl,\
  uint64_t: vkm_sqrtul,\
  float: sqrtf,\
  double: sqrt,\
  const int8_t: vkm_sqrtb,\
  const uint8_t: vkm_sqrtub,\
  const int16_t: vkm_sqrts,\
  const uint16_t: vkm_sqrtus,\
  const int32_t: vkm_sqrti,\
  const uint32_t: vkm_sqrtui,\
  const int64_t: vkm_sqrtl,\
  const uint64_t: vkm_sqrtul,\
  const float: sqrtf,\
  const double: sqrt\
)(x)

#define vkm_min(a, ...) _Generic(a,\
  int8_t: vkm_minb,\
  uint8_t: vkm_minub,\
  int16_t: vkm_mins,\
  uint16_t: vkm_minus,\
  int32_t: vkm_mini,\
  uint32_t: vkm_minui,\
  int64_t: vkm_minl,\
  uint64_t: vkm_minul,\
  float: vkm_minf,\
  double: vkm_min,\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_INPUT_ASSOC, CVKM_COMMA, min),\
  vkm_quat*: vkm_quat_min,\
  const int8_t: vkm_minb,\
  const uint8_t: vkm_minub,\
  const int16_t: vkm_mins,\
  const uint16_t: vkm_minus,\
  const int32_t: vkm_mini,\
  const uint32_t: vkm_minui,\
  const int64_t: vkm_minl,\
  const uint64_t: vkm_minul,\
  const float: vkm_minf,\
  const double: vkm_min,\
  const vkm_quat*: vkm_quat_min\
)(a, __VA_ARGS__)

#define vkm_scalar_min(a) _Generic(a,\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_INPUT_ASSOC, CVKM_COMMA, scalar_min),\
  vkm_quat*: vkm_quat_scalar_min,\
  const vkm_quat*: vkm_quat_scalar_min\
)(a)

#define vkm_max(a, ...) _Generic(a,\
  int8_t: vkm_maxb,\
  uint8_t: vkm_maxub,\
  int16_t: vkm_maxs,\
  uint16_t: vkm_maxus,\
  int32_t: vkm_maxi,\
  uint32_t: vkm_maxui,\
  int64_t: vkm_maxl,\
  uint64_t: vkm_maxul,\
  float: vkm_maxf,\
  double: vkm_max,\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_INPUT_ASSOC, CVKM_COMMA, max),\
  vkm_quat*: vkm_quat_max,\
  const int8_t: vkm_maxb,\
  const uint8_t: vkm_maxub,\
  const int16_t: vkm_maxs,\
  const uint16_t: vkm_maxus,\
  const int32_t: vkm_maxi,\
  const uint32_t: vkm_maxui,\
  const int64_t: vkm_maxl,\
  const uint64_t: vkm_maxul,\
  const float: vkm_maxf,\
  const double: vkm_max,\
  const vkm_quat*: vkm_quat_max\
)(a, __VA_ARGS__)

#define vkm_scalar_max(a) _Generic(a,\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_INPUT_ASSOC, CVKM_COMMA, scalar_max),\
  vkm_quat*: vkm_quat_scalar_max,\
  const vkm_quat*: vkm_quat_scalar_max\
)(a)

#define vkm_clamp(value, min, max) _Generic(value,\
  int8_t: vkm_clampb,\
  uint8_t: vkm_clampub,\
  int16_t: vkm_clamps,\
  uint16_t: vkm_clampus,\
  int32_t: vkm_clampi,\
  uint32_t: vkm_clampui,\
  int64_t: vkm_clampl,\
  uint64_t: vkm_clampul,\
  float: vkm_clampf,\
  double: vkm_clamp,\
  const int8_t: vkm_clampb,\
  const uint8_t: vkm_clampub,\
  const int16_t: vkm_clamps,\
  const uint16_t: vkm_clampus,\
  const int32_t: vkm_clampi,\
  const uint32_t: vkm_clampui,\
  const int64_t: vkm_clampl,\
  const uint64_t: vkm_clampul,\
  const float: vkm_clampf,\
  const double: vkm_clamp\
)(value, min, max)

#define vkm_abs(value) _Generic(value,\
  int8_t: vkm_absb,\
  int16_t: vkm_abss,\
  int32_t: vkm_absi,\
  int64_t: vkm_absl,\
  float: fabsf,\
  double: fabs,\
  const int8_t: vkm_absb,\
  const int16_t: vkm_abss,\
  const int32_t: vkm_absi,\
  const int64_t: vkm_absl,\
  const float: fabsf,\
  const double: fabs\
)(value)

#define CVKM_CONSTEXPR_MIN(a, b) ((a) < (b) ? (a) : (b))
#define CVKM_CONSTEXPR_MAX(a, b) ((a) > (b) ? (a) : (b))

#define vkm_inverse_sqrt(x) _Generic(x,\
  float: vkm_inverse_sqrtf,\
  double: vkm_inverse_sqrtd\
)(x)

#define vkm_pow(x, ...) _Generic(x,\
  int8_t: vkm_powb,\
  uint8_t: vkm_powub,\
  int16_t: vkm_pows,\
  uint16_t: vkm_powus,\
  int32_t: vkm_powi,\
  uint32_t: vkm_powui,\
  int64_t: vkm_powl,\
  uint64_t: vkm_powul,\
  float: powf,\
  double: pow,\
  const int8_t: vkm_powb,\
  const uint8_t: vkm_powub,\
  const int16_t: vkm_pows,\
  const uint16_t: vkm_powus,\
  const int32_t: vkm_powi,\
  const uint32_t: vkm_powui,\
  const int64_t: vkm_powl,\
  const uint64_t: vkm_powul,\
  const float: powf,\
  const double: pow\
)(x, __VA_ARGS__)

#define vkm_mod(x, ...) _Generic(x,\
    float: fmodf(x, __VA_ARGS__),\
    double: fmod(x, __VA_ARGS__),\
    const float: fmodf(x, __VA_ARGS__),\
    const double: fmod(x, __VA_ARGS__)\
)

#define CVKM_INTEGER_COMPONENT_SQUARED(value) \
  (_Generic((value),\
    int64_t: (long double)(value),\
    uint64_t: (long double)(value),\
    default: (double)(value)\
  ) * (value))

#define CVKM_INTEGER_MAGNITUDE(type, squared) \
  ((type)_Generic((squared),\
    double: cvkm_integer_magnitude_double,\
    long double: cvkm_integer_magnitude\
  )(\
    (squared),\
    _Generic((type)0,\
      int8_t: INT8_MAX,\
      uint8_t: UINT8_MAX,\
      int16_t: INT16_MAX,\
      uint16_t: UINT16_MAX,\
      int32_t: INT32_MAX,\
      uint32_t: UINT32_MAX,\
      int64_t: INT64_MAX,\
      uint64_t: UINT64_MAX\
    )\
  ))

static uint32_t cvkm_integer_magnitude_double(double squared, uint32_t max) {
  const double magnitude = sqrt(squared);
  return magnitude >= (double)max ? max : (uint32_t)magnitude;
}

static uint64_t cvkm_integer_magnitude(long double squared, uint64_t max) {
  const long double magnitude = sqrtl(squared);
  return magnitude >= (long double)max ? max : (uint64_t)magnitude;
}

#define CVKM_VEC_NORMALIZE(vec_type, scalar_type) static void vkm_##vec_type##_normalize(\
  const vkm_##vec_type* vec,\
  vkm_##vec_type* result\
) {\
  const scalar_type squared = vkm_##vec_type##_sqr_magnitude(vec);\
  const scalar_type inverse_length = squared == 0 ? (scalar_type)0 : vkm_inverse_sqrt(squared);\
  vkm_##vec_type##_mul_scalar(vec, inverse_length, result);\
}

#define CVKM_VEC2_MISC_OPERATIONS_IMPL(vec_type, scalar_type, magnitude) static scalar_type vkm_##vec_type##_dot(\
  const vkm_##vec_type* a,\
  const vkm_##vec_type* b\
) {\
  return CVKM_UNSIGNED_OPERAND(a->x) * b->x + CVKM_UNSIGNED_OPERAND(a->y) * b->y;\
}\
\
static scalar_type vkm_##vec_type##_sqr_magnitude(const vkm_##vec_type* vec) {\
  return vkm_##vec_type##_dot(vec, vec);\
}\
\
static scalar_type vkm_##vec_type##_magnitude(const vkm_##vec_type* vec) {\
  magnitude\
}\
\
static void vkm_##vec_type##_clear(vkm_##vec_type* vec) {\
  *vec = (vkm_##vec_type){ { (scalar_type)0, (scalar_type)0 } };\
}

#define CVKM_VEC2_MISC_OPERATIONS_FOR_UNSIGNED_INTS(vec_type, scalar_type) \
  CVKM_VEC2_MISC_OPERATIONS_IMPL(\
    vec_type,\
    scalar_type,\
    return CVKM_INTEGER_MAGNITUDE(\
      scalar_type,\
      CVKM_INTEGER_COMPONENT_SQUARED(vec->x)\
        + CVKM_INTEGER_COMPONENT_SQUARED(vec->y)\
    );\
  )

#define CVKM_VEC2_INVERT(vec_type) static void vkm_##vec_type##_invert(\
  const vkm_##vec_type* vec,\
  vkm_##vec_type* result\
) {\
  *result = (vkm_##vec_type){ { -vec->x, -vec->y } };\
}

#define CVKM_VEC2_NORMALIZE(vec_type, scalar_type) CVKM_VEC_NORMALIZE(vec_type, scalar_type)

#define CVKM_VEC2_MISC_OPERATIONS_FOR_INTS(vec_type, scalar_type)\
  CVKM_VEC2_MISC_OPERATIONS_FOR_UNSIGNED_INTS(vec_type, scalar_type)\
  CVKM_VEC2_INVERT(vec_type)

#define CVKM_VEC2_MISC_OPERATIONS(vec_type, scalar_type)\
  CVKM_VEC2_MISC_OPERATIONS_IMPL(\
    vec_type,\
    scalar_type,\
    return vkm_sqrt(vkm_##vec_type##_sqr_magnitude(vec));\
  )\
  CVKM_VEC2_INVERT(vec_type)\
  CVKM_VEC2_NORMALIZE(vec_type, scalar_type)

CVKM_VEC2_MISC_OPERATIONS_FOR_INTS(bvec2, int8_t)
CVKM_VEC2_MISC_OPERATIONS_FOR_UNSIGNED_INTS(ubvec2, uint8_t)
CVKM_VEC2_MISC_OPERATIONS_FOR_INTS(svec2, int16_t)
CVKM_VEC2_MISC_OPERATIONS_FOR_UNSIGNED_INTS(usvec2, uint16_t)
CVKM_VEC2_MISC_OPERATIONS_FOR_INTS(ivec2, int32_t)
CVKM_VEC2_MISC_OPERATIONS_FOR_UNSIGNED_INTS(uvec2, uint32_t)
CVKM_VEC2_MISC_OPERATIONS_FOR_INTS(lvec2, int64_t)
CVKM_VEC2_MISC_OPERATIONS_FOR_UNSIGNED_INTS(ulvec2, uint64_t)
CVKM_VEC2_MISC_OPERATIONS(vec2, float)
CVKM_VEC2_MISC_OPERATIONS(dvec2, double)

#define CVKM_VEC3_MISC_OPERATIONS_IMPL(vec_type, scalar_type, magnitude) static scalar_type vkm_##vec_type##_dot(\
  const vkm_##vec_type* a,\
  const vkm_##vec_type* b\
) {\
  return CVKM_UNSIGNED_OPERAND(a->x) * b->x + CVKM_UNSIGNED_OPERAND(a->y) * b->y + CVKM_UNSIGNED_OPERAND(a->z) * b->z;\
}\
\
static void vkm_##vec_type##_cross(const vkm_##vec_type* a, const vkm_##vec_type* b, vkm_##vec_type* result){\
  *result = (vkm_##vec_type){ {\
    CVKM_UNSIGNED_OPERAND(a->y) * b->z - CVKM_UNSIGNED_OPERAND(a->z) * b->y,\
    CVKM_UNSIGNED_OPERAND(a->z) * b->x - CVKM_UNSIGNED_OPERAND(a->x) * b->z,\
    CVKM_UNSIGNED_OPERAND(a->x) * b->y - CVKM_UNSIGNED_OPERAND(a->y) * b->x,\
  } };\
}\
\
static scalar_type vkm_##vec_type##_sqr_magnitude(const vkm_##vec_type* vec) {\
  return vkm_##vec_type##_dot(vec, vec);\
}\
\
static scalar_type vkm_##vec_type##_magnitude(const vkm_##vec_type* vec) {\
  magnitude\
}\
\
static void vkm_##vec_type##_clear(vkm_##vec_type* vec) {\
  *vec = (vkm_##vec_type){ { (scalar_type)0, (scalar_type)0, (scalar_type)0 } };\
}

#define CVKM_VEC3_MISC_OPERATIONS_FOR_UNSIGNED_INTS(vec_type, scalar_type) \
  CVKM_VEC3_MISC_OPERATIONS_IMPL(\
    vec_type,\
    scalar_type,\
    return CVKM_INTEGER_MAGNITUDE(\
      scalar_type,\
      CVKM_INTEGER_COMPONENT_SQUARED(vec->x)\
        + CVKM_INTEGER_COMPONENT_SQUARED(vec->y)\
        + CVKM_INTEGER_COMPONENT_SQUARED(vec->z)\
    );\
  )

#define CVKM_VEC3_INVERT(vec_type) static void vkm_##vec_type##_invert(\
  const vkm_##vec_type* vec,\
  vkm_##vec_type* result\
) {\
  *result = (vkm_##vec_type){ { -vec->x, -vec->y, -vec->z } };\
}

#define CVKM_VEC3_NORMALIZE(vec_type, scalar_type) CVKM_VEC_NORMALIZE(vec_type, scalar_type)

#define CVKM_VEC3_MISC_OPERATIONS_FOR_INTS(vec_type, scalar_type)\
  CVKM_VEC3_MISC_OPERATIONS_FOR_UNSIGNED_INTS(vec_type, scalar_type)\
  CVKM_VEC3_INVERT(vec_type)

#define CVKM_VEC3_MISC_OPERATIONS(vec_type, scalar_type)\
  CVKM_VEC3_MISC_OPERATIONS_IMPL(\
    vec_type,\
    scalar_type,\
    return vkm_sqrt(vkm_##vec_type##_sqr_magnitude(vec));\
  )\
  CVKM_VEC3_INVERT(vec_type)\
  CVKM_VEC3_NORMALIZE(vec_type, scalar_type)

CVKM_VEC3_MISC_OPERATIONS_FOR_INTS(bvec3, int8_t)
CVKM_VEC3_MISC_OPERATIONS_FOR_UNSIGNED_INTS(ubvec3, uint8_t)
CVKM_VEC3_MISC_OPERATIONS_FOR_INTS(svec3, int16_t)
CVKM_VEC3_MISC_OPERATIONS_FOR_UNSIGNED_INTS(usvec3, uint16_t)
CVKM_VEC3_MISC_OPERATIONS_FOR_INTS(ivec3, int32_t)
CVKM_VEC3_MISC_OPERATIONS_FOR_UNSIGNED_INTS(uvec3, uint32_t)
CVKM_VEC3_MISC_OPERATIONS_FOR_INTS(lvec3, int64_t)
CVKM_VEC3_MISC_OPERATIONS_FOR_UNSIGNED_INTS(ulvec3, uint64_t)
CVKM_VEC3_MISC_OPERATIONS(vec3, float)
CVKM_VEC3_MISC_OPERATIONS(dvec3, double)

#define CVKM_VEC4_MISC_OPERATIONS_IMPL(vec_type, scalar_type, magnitude) static scalar_type vkm_##vec_type##_dot(\
  const vkm_##vec_type* a,\
  const vkm_##vec_type* b\
) {\
  return CVKM_UNSIGNED_OPERAND(a->x) * b->x + CVKM_UNSIGNED_OPERAND(a->y) * b->y + CVKM_UNSIGNED_OPERAND(a->z) * b->z + CVKM_UNSIGNED_OPERAND(a->w) * b->w;\
}\
\
static scalar_type vkm_##vec_type##_sqr_magnitude(const vkm_##vec_type* vec) {\
  return vkm_##vec_type##_dot(vec, vec);\
}\
\
static scalar_type vkm_##vec_type##_magnitude(const vkm_##vec_type* vec) {\
  magnitude\
}\
\
static void vkm_##vec_type##_clear(vkm_##vec_type* vec) {\
  *vec = (vkm_##vec_type){ { (scalar_type)0, (scalar_type)0, (scalar_type)0, (scalar_type)0 } };\
}

#define CVKM_VEC4_MISC_OPERATIONS_FOR_UNSIGNED_INTS(vec_type, scalar_type) \
  CVKM_VEC4_MISC_OPERATIONS_IMPL(\
    vec_type,\
    scalar_type,\
    return CVKM_INTEGER_MAGNITUDE(\
      scalar_type,\
      CVKM_INTEGER_COMPONENT_SQUARED(vec->x)\
        + CVKM_INTEGER_COMPONENT_SQUARED(vec->y)\
        + CVKM_INTEGER_COMPONENT_SQUARED(vec->z)\
        + CVKM_INTEGER_COMPONENT_SQUARED(vec->w)\
    );\
  )

#define CVKM_VEC4_INVERT(vec_type) static void vkm_##vec_type##_invert(\
  const vkm_##vec_type* vec,\
  vkm_##vec_type* result\
) {\
  *result = (vkm_##vec_type){ { -vec->x, -vec->y, -vec->z, -vec->w } };\
}

#define CVKM_VEC4_NORMALIZE(vec_type, scalar_type) CVKM_VEC_NORMALIZE(vec_type, scalar_type)

#define CVKM_VEC4_MISC_OPERATIONS_FOR_INTS(vec_type, scalar_type)\
  CVKM_VEC4_MISC_OPERATIONS_FOR_UNSIGNED_INTS(vec_type, scalar_type)\
  CVKM_VEC4_INVERT(vec_type)

#define CVKM_VEC4_MISC_OPERATIONS(vec_type, scalar_type)\
  CVKM_VEC4_MISC_OPERATIONS_IMPL(\
    vec_type,\
    scalar_type,\
    return vkm_sqrt(vkm_##vec_type##_sqr_magnitude(vec));\
  )\
  CVKM_VEC4_INVERT(vec_type)\
  CVKM_VEC4_NORMALIZE(vec_type, scalar_type)

CVKM_VEC4_MISC_OPERATIONS_FOR_INTS(bvec4, int8_t)
CVKM_VEC4_MISC_OPERATIONS_FOR_UNSIGNED_INTS(ubvec4, uint8_t)
CVKM_VEC4_MISC_OPERATIONS_FOR_INTS(svec4, int16_t)
CVKM_VEC4_MISC_OPERATIONS_FOR_UNSIGNED_INTS(usvec4, uint16_t)
CVKM_VEC4_MISC_OPERATIONS_FOR_INTS(ivec4, int32_t)
CVKM_VEC4_MISC_OPERATIONS_FOR_UNSIGNED_INTS(uvec4, uint32_t)
CVKM_VEC4_MISC_OPERATIONS_FOR_INTS(lvec4, int64_t)
CVKM_VEC4_MISC_OPERATIONS_FOR_UNSIGNED_INTS(ulvec4, uint64_t)
CVKM_VEC4_MISC_OPERATIONS(vec4, float)
CVKM_VEC4_MISC_OPERATIONS(dvec4, double)

static float vkm_quat_sqr_magnitude(const vkm_quat* quaternion) {
  return quaternion->x * quaternion->x + quaternion->y * quaternion->y
       + quaternion->z * quaternion->z + quaternion->w * quaternion->w;
}

static float vkm_quat_magnitude(const vkm_quat* quaternion) {
  return sqrtf(vkm_quat_sqr_magnitude(quaternion));
}

static void vkm_quat_normalize(const vkm_quat* quaternion, vkm_quat* result) {
  const float factor = 1.0f / vkm_quat_magnitude(quaternion);
  for (int index = 0; index < 4; ++index) {
    result->raw[index] = quaternion->raw[index] * factor;
  }
}

// Inverse rows are scaled cross products of the input columns.
static void cvkm_inverse_rows(const vkm_vec3* columns, vkm_vec3* rows) {
  vkm_vec3_cross(columns + 1, columns + 2, rows);
  vkm_vec3_cross(columns + 2, columns, rows + 1);
  vkm_vec3_cross(columns, columns + 1, rows + 2);
  const float factor = 1.0f / vkm_vec3_dot(columns, rows);
  for (int index = 0; index < 3; ++index) {
    vkm_vec3_mul_scalar(rows + index, factor, rows + index);
  }
}

static void vkm_mat3_invert(const vkm_mat3* matrix, vkm_mat3* result) {
  vkm_vec3 rows[3];
  cvkm_inverse_rows(matrix->columns, rows);
  *result = (vkm_mat3){
    .m00 = rows[0].x, .m01 = rows[1].x, .m02 = rows[2].x,
    .m10 = rows[0].y, .m11 = rows[1].y, .m12 = rows[2].y,
    .m20 = rows[0].z, .m21 = rows[1].z, .m22 = rows[2].z,
  };
}

static void cvkm_mat4_invert_affine(const vkm_mat4* mat, vkm_mat4* result) {
  const vkm_vec3 columns[] = {
    { { mat->m00, mat->m01, mat->m02 } },
    { { mat->m10, mat->m11, mat->m12 } },
    { { mat->m20, mat->m21, mat->m22 } },
  };
  const vkm_vec3 translation = { { mat->m30, mat->m31, mat->m32 } };
  vkm_vec3 rows[3];
  cvkm_inverse_rows(columns, rows);
  *result = (vkm_mat4){
    .m00 = rows[0].x, .m01 = rows[1].x, .m02 = rows[2].x,
    .m10 = rows[0].y, .m11 = rows[1].y, .m12 = rows[2].y,
    .m20 = rows[0].z, .m21 = rows[1].z, .m22 = rows[2].z,
    .m30 = -vkm_vec3_dot(&rows[0], &translation),
    .m31 = -vkm_vec3_dot(&rows[1], &translation),
    .m32 = -vkm_vec3_dot(&rows[2], &translation),
    .m33 = 1.0f,
  };
}

static void vkm_mat4_invert(const vkm_mat4* mat, vkm_mat4* result) {
  if (mat->m33 == 1.0f && mat->m03 == 0.0f && mat->m13 == 0.0f && mat->m23 == 0.0f) {
    cvkm_mat4_invert_affine(mat, result);
    return;
  }

  const float a01 = mat->m00 * mat->m11 - mat->m01 * mat->m10;
  const float a02 = mat->m00 * mat->m12 - mat->m02 * mat->m10;
  const float a03 = mat->m00 * mat->m13 - mat->m03 * mat->m10;
  const float a12 = mat->m01 * mat->m12 - mat->m02 * mat->m11;
  const float a13 = mat->m01 * mat->m13 - mat->m03 * mat->m11;
  const float a23 = mat->m02 * mat->m13 - mat->m03 * mat->m12;

  const float b01 = mat->m20 * mat->m31 - mat->m21 * mat->m30;
  const float b02 = mat->m20 * mat->m32 - mat->m22 * mat->m30;
  const float b03 = mat->m20 * mat->m33 - mat->m23 * mat->m30;
  const float b12 = mat->m21 * mat->m32 - mat->m22 * mat->m31;
  const float b13 = mat->m21 * mat->m33 - mat->m23 * mat->m31;
  const float b23 = mat->m22 * mat->m33 - mat->m23 * mat->m32;

  const float inverse_determinant = 1.0f / (a01 * b23 + a03 * b12 + a12 * b03 + a23 * b01 - a02 * b13 - a13 * b02);
  const float negative_inverse_determinant = -inverse_determinant;

  *result = (vkm_mat4){
    .m00 = (mat->m11 * b23 - mat->m12 * b13 + mat->m13 * b12) * inverse_determinant,
    .m01 = (mat->m01 * b23 - mat->m02 * b13 + mat->m03 * b12) * negative_inverse_determinant,
    .m02 = (mat->m31 * a23 - mat->m32 * a13 + mat->m33 * a12) * inverse_determinant,
    .m03 = (mat->m21 * a23 - mat->m22 * a13 + mat->m23 * a12) * negative_inverse_determinant,

    .m10 = (mat->m10 * b23 - mat->m12 * b03 + mat->m13 * b02) * negative_inverse_determinant,
    .m11 = (mat->m00 * b23 - mat->m02 * b03 + mat->m03 * b02) * inverse_determinant,
    .m12 = (mat->m30 * a23 - mat->m32 * a03 + mat->m33 * a02) * negative_inverse_determinant,
    .m13 = (mat->m20 * a23 - mat->m22 * a03 + mat->m23 * a02) * inverse_determinant,

    .m20 = (mat->m10 * b13 - mat->m11 * b03 + mat->m13 * b01) * inverse_determinant,
    .m21 = (mat->m00 * b13 - mat->m01 * b03 + mat->m03 * b01) * negative_inverse_determinant,
    .m22 = (mat->m30 * a13 - mat->m31 * a03 + mat->m33 * a01) * inverse_determinant,
    .m23 = (mat->m20 * a13 - mat->m21 * a03 + mat->m23 * a01) * negative_inverse_determinant,

    .m30 = (mat->m10 * b12 - mat->m11 * b02 + mat->m12 * b01) * negative_inverse_determinant,
    .m31 = (mat->m00 * b12 - mat->m01 * b02 + mat->m02 * b01) * inverse_determinant,
    .m32 = (mat->m30 * a12 - mat->m31 * a02 + mat->m32 * a01) * negative_inverse_determinant,
    .m33 = (mat->m20 * a12 - mat->m21 * a02 + mat->m22 * a01) * inverse_determinant,
  };
}

static void vkm_mat3_transpose(const vkm_mat3* mat, vkm_mat3* result) {
  *result = (vkm_mat3){
    .m00 = mat->m00, .m01 = mat->m10, .m02 = mat->m20,
    .m10 = mat->m01, .m11 = mat->m11, .m12 = mat->m21,
    .m20 = mat->m02, .m21 = mat->m12, .m22 = mat->m22,
  };
}

static void vkm_mat4_transpose(const vkm_mat4* mat, vkm_mat4* result) {
  *result = (vkm_mat4){
    .m00 = mat->m00, .m01 = mat->m10, .m02 = mat->m20, .m03 = mat->m30,
    .m10 = mat->m01, .m11 = mat->m11, .m12 = mat->m21, .m13 = mat->m31,
    .m20 = mat->m02, .m21 = mat->m12, .m22 = mat->m22, .m23 = mat->m32,
    .m30 = mat->m03, .m31 = mat->m13, .m32 = mat->m23, .m33 = mat->m33,
  };
}

#define vkm_dot(a, ...) _Generic(a,\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_INPUT_ASSOC, CVKM_COMMA, dot)\
)(a, __VA_ARGS__)

#define vkm_cross(a, b, result) _Generic(result,\
  CVKM_VECTOR_TYPES_FOR_DIMENSION(CVKM_VECTOR_OUTPUT_ASSOC, CVKM_COMMA, 3, cross)\
)(a, b, result)

#define vkm_sqr_magnitude(...) _Generic(__VA_ARGS__,\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_INPUT_ASSOC, CVKM_COMMA, sqr_magnitude),\
  vkm_quat*: vkm_quat_sqr_magnitude,\
  const vkm_quat*: vkm_quat_sqr_magnitude\
)(__VA_ARGS__)

#define vkm_magnitude(...) _Generic(__VA_ARGS__,\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_INPUT_ASSOC, CVKM_COMMA, magnitude),\
  vkm_quat*: vkm_quat_magnitude,\
  const vkm_quat*: vkm_quat_magnitude\
)(__VA_ARGS__)

#define vkm_length(...) vkm_magnitude(__VA_ARGS__)

#define vkm_normalize(vec, result) _Generic(result,\
  vkm_quat*: vkm_quat_normalize,\
  vkm_vec2*: vkm_vec2_normalize,\
  vkm_dvec2*: vkm_dvec2_normalize,\
  vkm_vec3*: vkm_vec3_normalize,\
  vkm_dvec3*: vkm_dvec3_normalize,\
  vkm_vec4*: vkm_vec4_normalize,\
  vkm_dvec4*: vkm_dvec4_normalize\
)(vec, result)

#define vkm_clear(vec) _Generic(vec,\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_OUTPUT_ASSOC, CVKM_COMMA, clear)\
)(vec)

#define vkm_invert(a, result) _Generic(result,\
  vkm_bvec2*: vkm_bvec2_invert,\
  vkm_svec2*: vkm_svec2_invert,\
  vkm_ivec2*: vkm_ivec2_invert,\
  vkm_lvec2*: vkm_lvec2_invert,\
  vkm_vec2*: vkm_vec2_invert,\
  vkm_dvec2*: vkm_dvec2_invert,\
  vkm_bvec3*: vkm_bvec3_invert,\
  vkm_svec3*: vkm_svec3_invert,\
  vkm_ivec3*: vkm_ivec3_invert,\
  vkm_lvec3*: vkm_lvec3_invert,\
  vkm_vec3*: vkm_vec3_invert,\
  vkm_dvec3*: vkm_dvec3_invert,\
  vkm_bvec4*: vkm_bvec4_invert,\
  vkm_svec4*: vkm_svec4_invert,\
  vkm_ivec4*: vkm_ivec4_invert,\
  vkm_lvec4*: vkm_lvec4_invert,\
  vkm_vec4*: vkm_vec4_invert,\
  vkm_dvec4*: vkm_dvec4_invert,\
  vkm_quat*: vkm_quat_invert,\
  vkm_mat3*: vkm_mat3_invert,\
  vkm_mat4*: vkm_mat4_invert\
)(a, result)

#define vkm_transpose(mat, result) _Generic(result,\
  vkm_mat3*: vkm_mat3_transpose,\
  vkm_mat4*: vkm_mat4_transpose\
)(mat, result)

#define CVKM_COMPARE_COMPONENT(member, a, b, operator) && (a)->member operator (b)->member

#define CVKM_VEC_LOGICAL_OPERATION(dim, type, operation, operator) static bool vkm_##type##_##operation(\
  const vkm_##type* a,\
  const vkm_##type* b\
) {\
  return true CVKM_VECTOR_COMPONENTS_##dim(CVKM_COMPARE_COMPONENT, a, b, operator);\
}

#define CVKM_VEC_LOGICAL_OPERATIONS(dim, type) \
  CVKM_VEC_LOGICAL_OPERATION(dim, type, eq, ==)\
  CVKM_VEC_LOGICAL_OPERATION(dim, type, lt, <)\
  CVKM_VEC_LOGICAL_OPERATION(dim, type, gt, >)\
  CVKM_VEC_LOGICAL_OPERATION(dim, type, le, <=)\
  CVKM_VEC_LOGICAL_OPERATION(dim, type, ge, >=)

#define CVKM_DEFINE_VECTOR_COMPARISONS(vec_type, scalar_type, dim) CVKM_VEC_LOGICAL_OPERATIONS(dim, vec_type)

#define CVKM_VEC2_LOGICAL_OPERATION(type, operation, operator) CVKM_VEC_LOGICAL_OPERATION(2, type, operation, operator)

#define CVKM_VEC2_LOGICAL_OPERATIONS(type) CVKM_VEC_LOGICAL_OPERATIONS(2, type)

CVKM_VECTOR_TYPES_FOR_DIMENSION(CVKM_DEFINE_VECTOR_COMPARISONS, CVKM_NO_SEPARATOR, 2, 2)

#define CVKM_VEC3_LOGICAL_OPERATION(type, operation, operator) CVKM_VEC_LOGICAL_OPERATION(3, type, operation, operator)

#define CVKM_VEC3_LOGICAL_OPERATIONS(type) CVKM_VEC_LOGICAL_OPERATIONS(3, type)

CVKM_VECTOR_TYPES_FOR_DIMENSION(CVKM_DEFINE_VECTOR_COMPARISONS, CVKM_NO_SEPARATOR, 3, 3)

#define CVKM_VEC4_LOGICAL_OPERATION(type, operation, operator) CVKM_VEC_LOGICAL_OPERATION(4, type, operation, operator)

#define CVKM_VEC4_LOGICAL_OPERATIONS(type) CVKM_VEC_LOGICAL_OPERATIONS(4, type)

CVKM_VECTOR_TYPES_FOR_DIMENSION(CVKM_DEFINE_VECTOR_COMPARISONS, CVKM_NO_SEPARATOR, 4, 4)

#define vkm_eq(a, ...) _Generic(a,\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_INPUT_ASSOC, CVKM_COMMA, eq)\
)(a, __VA_ARGS__)

#define vkm_lt(a, ...) _Generic(a,\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_INPUT_ASSOC, CVKM_COMMA, lt)\
)(a, __VA_ARGS__)

#define vkm_gt(a, ...) _Generic(a,\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_INPUT_ASSOC, CVKM_COMMA, gt)\
)(a, __VA_ARGS__)

#define vkm_le(a, ...) _Generic(a,\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_INPUT_ASSOC, CVKM_COMMA, le)\
)(a, __VA_ARGS__)

#define vkm_ge(a, ...) _Generic(a,\
  CVKM_VECTOR_TYPES(CVKM_VECTOR_INPUT_ASSOC, CVKM_COMMA, ge)\
)(a, __VA_ARGS__)

static void vkm_orthogonal_lh_zo(
  const float left,
  const float right,
  const float bottom,
  const float top,
  const float near_z,
  const float far_z,
  vkm_mat4* result
) {
  const float x_reciprocal = 1.0f / (right - left);
  const float y_reciprocal = 1.0f / (top - bottom);
  const float z_reciprocal = 1.0f / (far_z - near_z);

  // @formatter:off
  *result = (vkm_mat4){ .raw = {
    2.0f * x_reciprocal,            0.0f,                           0.0f,                   0.0f,
    0.0f,                           2.0f * y_reciprocal,            0.0f,                   0.0f,
    0.0f,                           0.0f,                           z_reciprocal,           0.0f,
    -(right + left) * x_reciprocal, -(top + bottom) * y_reciprocal, near_z * -z_reciprocal, 1.0f,
  }};
  // @formatter:on
}

static void vkm_orthogonal_lh_no(
  const float left,
  const float right,
  const float bottom,
  const float top,
  const float near_z,
  const float far_z,
  vkm_mat4* result
) {
  const float x_reciprocal = 1.0f / (right - left);
  const float y_reciprocal = 1.0f / (top - bottom);
  const float z_reciprocal = 1.0f / (far_z - near_z);

  // @formatter:off
  *result = (vkm_mat4){ .raw = {
    2.0f * x_reciprocal,            0.0f,                           0.0f,                             0.0f,
    0.0f,                           2.0f * y_reciprocal,            0.0f,                             0.0f,
    0.0f,                           0.0f,                           2.0f * z_reciprocal,              0.0f,
    -(right + left) * x_reciprocal, -(top + bottom) * y_reciprocal, (far_z + near_z) * -z_reciprocal, 1.0f,
  }};
  // @formatter:on
}

static void vkm_orthogonal_rh_zo(
  const float left,
  const float right,
  const float bottom,
  const float top,
  const float near_z,
  const float far_z,
  vkm_mat4* result
) {
  const float x_reciprocal = 1.0f / (right - left);
  const float y_reciprocal = 1.0f / (top - bottom);
  const float z_reciprocal = -1.0f / (far_z - near_z);

  // @formatter:off
  *result = (vkm_mat4){ .raw = {
    2.0f * x_reciprocal,            0.0f,                           0.0f,                  0.0f,
    0.0f,                           2.0f * y_reciprocal,            0.0f,                  0.0f,
    0.0f,                           0.0f,                           z_reciprocal,          0.0f,
    -(right + left) * x_reciprocal, -(top + bottom) * y_reciprocal, near_z * z_reciprocal, 1.0f,
  }};
  // @formatter:on
}

static void vkm_orthogonal_rh_no(
  const float left,
  const float right,
  const float bottom,
  const float top,
  const float near_z,
  const float far_z,
  vkm_mat4* result
) {
  const float x_reciprocal = 1.0f / (right - left);
  const float y_reciprocal = 1.0f / (top - bottom);
  const float z_reciprocal = -1.0f / (far_z - near_z);

  // @formatter:off
  *result = (vkm_mat4){ .raw = {
    2.0f * x_reciprocal,            0.0f,                           0.0f,                            0.0f,
    0.0f,                           2.0f * y_reciprocal,            0.0f,                            0.0f,
    0.0f,                           0.0f,                           2.0f * z_reciprocal,             0.0f,
    -(right + left) * x_reciprocal, -(top + bottom) * y_reciprocal, (far_z + near_z) * z_reciprocal, 1.0f,
  }};
  // @formatter:on
}

#ifdef CVKM_LH_ZO
#define vkm_orthogonal vkm_orthogonal_lh_zo
#elif defined(CVKM_LH_NO)
#define vkm_orthogonal vkm_orthogonal_lh_no
#elif defined(CVKM_RH_ZO)
#define vkm_orthogonal vkm_orthogonal_rh_zo
#elif defined(CVKM_RH_NO)
#define vkm_orthogonal vkm_orthogonal_rh_no
#endif

static void vkm_perspective_lh_zo(
  const float field_of_view,
  const float aspect_ratio,
  const float near_plane,
  const float far_plane,
  vkm_mat4* result
) {
  const float focal_length = 1.0f / vkm_tan(field_of_view * 0.5f);
  const float depth_normalization_factor = 1.0f / (near_plane - far_plane);

  *result = (vkm_mat4){
    .m00 = focal_length / aspect_ratio,
    .m11 = focal_length,
    .m22 = -far_plane * depth_normalization_factor,
    .m23 = 1.0f,
    .m32 = near_plane * far_plane * depth_normalization_factor,
  };
}

static void vkm_perspective_lh_no(
  const float field_of_view,
  const float aspect_ratio,
  const float near_plane,
  const float far_plane,
  vkm_mat4* result
) {
  const float focal_length = 1.0f / vkm_tan(field_of_view * 0.5f);
  const float depth_normalization_factor = 1.0f / (near_plane - far_plane);

  *result = (vkm_mat4){
    .m00 = focal_length / aspect_ratio,
    .m11 = focal_length,
    .m22 = -(near_plane + far_plane) * depth_normalization_factor,
    .m23 = 1.0f,
    .m32 = 2.0f * near_plane * far_plane * depth_normalization_factor,
  };
}

static void vkm_perspective_rh_zo(
  float field_of_view,
  float aspect_ratio,
  float near_plane,
  float far_plane,
  vkm_mat4* result
) {
  const float focal_length = 1.0f / vkm_tan(field_of_view * 0.5f);
  const float depth_normalization_factor = 1.0f / (near_plane - far_plane);

  *result = (vkm_mat4){
    .m00 = focal_length / aspect_ratio,
    .m11 = focal_length,
    .m22 = far_plane * depth_normalization_factor,
    .m23 = -1.0f,
    .m32 = near_plane * far_plane * depth_normalization_factor,
  };
}

static void vkm_perspective_rh_no(
  float field_of_view,
  float aspect_ratio,
  float near_plane,
  float far_plane,
  vkm_mat4* result
) {
  const float focal_length = 1.0f / vkm_tan(field_of_view * 0.5f);
  const float depth_normalization_factor = 1.0f / (near_plane - far_plane);

  *result = (vkm_mat4){
    .m00 = focal_length / aspect_ratio,
    .m11 = focal_length,
    .m22 = (near_plane + far_plane) * depth_normalization_factor,
    .m23 = -1.0f,
    .m32 = 2.0f * near_plane * far_plane * depth_normalization_factor,
  };
}

#ifdef CVKM_LH_ZO
#define vkm_perspective vkm_perspective_lh_zo
#elif defined(CVKM_LH_NO)
#define vkm_perspective vkm_perspective_lh_no
#elif defined(CVKM_RH_ZO)
#define vkm_perspective vkm_perspective_rh_zo
#elif defined(CVKM_RH_NO)
#define vkm_perspective vkm_perspective_rh_no
#endif

// Column-wise operations for square float matrices.
#define CVKM_MATRIX_OPERATIONS(dim) \
static void vkm_mat##dim##_add(const vkm_mat##dim* left, const vkm_mat##dim* right, vkm_mat##dim* result) {\
  for (int index = 0; index < dim; ++index) {\
    vkm_vec##dim##_add(left->columns + index, right->columns + index, result->columns + index);\
  }\
}\
static void vkm_mat##dim##_sub(const vkm_mat##dim* left, const vkm_mat##dim* right, vkm_mat##dim* result) {\
  for (int index = 0; index < dim; ++index) {\
    vkm_vec##dim##_sub(left->columns + index, right->columns + index, result->columns + index);\
  }\
}\
static void vkm_mat##dim##_mul_scalar(const vkm_mat##dim* left, float scalar, vkm_mat##dim* result) {\
  for (int index = 0; index < dim; ++index) {\
    vkm_vec##dim##_mul_scalar(left->columns + index, scalar, result->columns + index);\
  }\
}\
static void vkm_mat##dim##_div_scalar(const vkm_mat##dim* left, float scalar, vkm_mat##dim* result) {\
  for (int index = 0; index < dim; ++index) {\
    vkm_vec##dim##_div_scalar(left->columns + index, scalar, result->columns + index);\
  }\
}\
static void vkm_mat##dim##_negate(const vkm_mat##dim* left, vkm_mat##dim* result) {\
  for (int index = 0; index < dim; ++index) {\
    vkm_vec##dim##_invert(left->columns + index, result->columns + index);\
  }\
}

CVKM_MATRIX_OPERATIONS(3)
CVKM_MATRIX_OPERATIONS(4)
#undef CVKM_MATRIX_OPERATIONS

static void vkm_mat3_mul_vec3(const vkm_mat3* matrix, const vkm_vec3* vector, vkm_vec3* result) {
  vkm_vec3 product;
  vkm_vec3_mul_scalar(matrix->columns, vector->x, &product);
  vkm_vec3_muladd_scalar(matrix->columns + 1, vector->y, &product);
  vkm_vec3_muladd_scalar(matrix->columns + 2, vector->z, &product);
  *result = product;
}

static void vkm_mat3_mul(const vkm_mat3* left, const vkm_mat3* right, vkm_mat3* result) {
  vkm_mat3 product;
  for (int column = 0; column < 3; ++column) {
    vkm_mat3_mul_vec3(left, right->columns + column, product.columns + column);
  }
  *result = product;
}

// Combine the first three columns for rotation and affine products.
static void cvkm_mat4_mul_column3(const vkm_mat4* a, const vkm_vec4* b, vkm_vec4* result) {
  vkm_vec4_mul_scalar(a->columns, b->x, result);
  vkm_vec4_muladd_scalar(a->columns + 1, b->y, result);
  vkm_vec4_muladd_scalar(a->columns + 2, b->z, result);
}

static void vkm_mat4_mul_vec4(const vkm_mat4* matrix, const vkm_vec4* vector, vkm_vec4* result) {
  vkm_vec4 product;
  cvkm_mat4_mul_column3(matrix, vector, &product);
  vkm_vec4_muladd_scalar(matrix->columns + 3, vector->w, &product);
  *result = product;
}

static void vkm_mat4_mul(const vkm_mat4* a, const vkm_mat4* b, vkm_mat4* result) {
  vkm_mat4 product;
  for (int column = 0; column < 4; ++column) {
    vkm_mat4_mul_vec4(a, b->columns + column, product.columns + column);
  }
  *result = product;
}

static void vkm_mat4_mul_transform(const vkm_mat4* a, const vkm_mat4* b, vkm_mat4* result) {
  vkm_mat4 product;
  for (int column = 0; column < 4; ++column) {
    cvkm_mat4_mul_column3(a, b->columns + column, product.columns + column);
  }
  vkm_vec4_muladd_scalar(a->columns + 3, b->m33, product.columns + 3);
  *result = product;
}

static void vkm_mat4_mul_rotation(const vkm_mat4* a, const vkm_mat4* b, vkm_mat4* result) {
  vkm_mat4 product;
  for (int column = 0; column < 3; ++column) {
    cvkm_mat4_mul_column3(a, b->columns + column, product.columns + column);
  }
  product.columns[3] = a->columns[3];
  *result = product;
}

static void vkm_quat_make_rotation(const float angle, const vkm_vec3* axis, vkm_versor* result) {
  const float half_angle = angle * 0.5f;
  const float inverse_length = vkm_inverse_sqrtf(vkm_vec3_sqr_magnitude(axis));
  const float scale = sinf(half_angle) * inverse_length;
  *result = (vkm_versor){ {
    axis->x * scale,
    axis->y * scale,
    axis->z * scale,
    cosf(half_angle),
  } };
}

static void cvkm_vec3_normalize_direction(const vkm_vec3* direction, vkm_vec3* result) {
  const float inverse_length = vkm_inverse_sqrtf(vkm_vec3_sqr_magnitude(direction));
  vkm_vec3_mul_scalar(direction, inverse_length, result);
}

static void vkm_mat4_make_rotation(const float angle, const vkm_vec3* axis, vkm_mat4* result) {
  const float cosine = cosf(angle);
  vkm_vec3 axis_normalized;
  vkm_vec3 vec_cosine;
  vkm_vec3 vec_sine;

  cvkm_vec3_normalize_direction(axis, &axis_normalized);
  vkm_vec3_mul_scalar(&axis_normalized, 1.0f - cosine, &vec_cosine);
  vkm_vec3_mul_scalar(&axis_normalized, sinf(angle), &vec_sine);

  const float xy = axis_normalized.x * vec_cosine.y;
  const float xz = axis_normalized.x * vec_cosine.z;
  const float yz = axis_normalized.y * vec_cosine.z;

  *result = (vkm_mat4){
    .m00 = axis_normalized.x * vec_cosine.x + cosine,
    .m01 = xy + vec_sine.z,
    .m02 = xz - vec_sine.y,
    .m10 = xy - vec_sine.z,
    .m11 = axis_normalized.y * vec_cosine.y + cosine,
    .m12 = yz + vec_sine.x,
    .m20 = xz + vec_sine.y,
    .m21 = yz - vec_sine.x,
    .m22 = axis_normalized.z * vec_cosine.z + cosine,
    .m33 = 1.0f,
  };
}

#define vkm_make_rotation(angle, axis, result) _Generic(result,\
  vkm_versor*: vkm_quat_make_rotation,\
  vkm_mat4*: vkm_mat4_make_rotation\
)(angle, axis, result)

static void vkm_translate_vec2(vkm_mat4* matrix, const vkm_vec2* translation) {
  vkm_muladd(matrix->columns, translation->x, matrix->columns + 3);
  vkm_muladd(matrix->columns + 1, translation->y, matrix->columns + 3);
}

static void vkm_translate_vec3(vkm_mat4* matrix, const vkm_vec3* translation) {
  vkm_muladd(matrix->columns, translation->x, matrix->columns + 3);
  vkm_muladd(matrix->columns + 1, translation->y, matrix->columns + 3);
  vkm_muladd(matrix->columns + 2, translation->z, matrix->columns + 3);
}

#define vkm_translate(matrix, ...) _Generic(__VA_ARGS__,\
  vkm_vec2*: vkm_translate_vec2,\
  vkm_vec3*: vkm_translate_vec3,\
  const vkm_vec2*: vkm_translate_vec2,\
  const vkm_vec3*: vkm_translate_vec3\
)(matrix, __VA_ARGS__)

static void vkm_rotate(vkm_mat4* matrix, const float angle, const vkm_vec3* axis) {
  vkm_mat4 rotation;
  vkm_make_rotation(angle, axis, &rotation);
  vkm_mat4_mul_rotation(matrix, &rotation, matrix);
}

static void vkm_scale(vkm_mat4* matrix, const vkm_vec3* vector) {
  vkm_mul(matrix->columns, vector->x, matrix->columns);
  vkm_mul(matrix->columns + 1, vector->y, matrix->columns + 1);
  vkm_mul(matrix->columns + 2, vector->z, matrix->columns + 2);
}

static void vkm_quat_to_mat4(const vkm_versor* versor, vkm_mat4* result) {
  const float scale = 2.0f / vkm_quat_sqr_magnitude(versor);
  const float x = scale * versor->x;
  const float y = scale * versor->y;
  const float z = scale * versor->z;
  const float w = scale * versor->w;

  const float xx = x * versor->x;
  const float yy = y * versor->y;
  const float zz = z * versor->z;
  const float xy = x * versor->y;
  const float yz = y * versor->z;
  const float xz = x * versor->z;
  const float wx = w * versor->x;
  const float wy = w * versor->y;
  const float wz = w * versor->z;

  *result = (vkm_mat4){
    .m00 = 1.0f - yy - zz, .m01 = xy + wz,         .m02 = xz - wy,
    .m10 = xy - wz,         .m11 = 1.0f - xx - zz, .m12 = yz + wx,
    .m20 = xz + wy,         .m21 = yz - wx,         .m22 = 1.0f - xx - yy,
    .m33 = 1.0f,
  };
}

static void vkm_mat4_to_euler(const vkm_mat4* matrix, vkm_vec3* result) {
  const float y_sine = matrix->m20;
  if (y_sine <= -1.0f || y_sine >= 1.0f) {
    // Gimbal lock: there are multiple correct answers!
    // Roundoff can push the sine outside [-1, 1].
    const float sign = copysignf(1.0f, y_sine);
    *result = (vkm_vec3){ {
      atan2f(matrix->m01, matrix->m11) * sign,
      CVKM_PI_2_F * sign,
      0.0f, // Arbitrarily set to 0.
    } };
    return;
  }

  // All three angles are well-defined in the chosen ranges, all good.
  *result = (vkm_vec3){ {
    atan2f(-matrix->m21, matrix->m22),
    asinf(y_sine),
    atan2f(-matrix->m10, matrix->m00),
  } };
}

static void vkm_euler_to_mat4(const vkm_vec3* euler, vkm_mat4* result) {
  const float x_sine = vkm_sin(euler->x);
  const float x_cosine = vkm_cos(euler->x);
  const float y_sine = vkm_sin(euler->y);
  const float y_cosine = vkm_cos(euler->y);
  const float z_sine = vkm_sin(euler->z);
  const float z_cosine = vkm_cos(euler->z);

  const float z_cosine_times_x_sine = z_cosine * x_sine;
  const float x_cosine_times_z_cosine = x_cosine * z_cosine;
  const float y_sine_times_z_sine = y_sine * z_sine;

  // Set the rotation portion of the matrix.
  result->m00 = y_cosine * z_cosine;
  result->m01 = z_cosine_times_x_sine * y_sine + x_cosine * z_sine;
  result->m02 = -x_cosine_times_z_cosine * y_sine + x_sine * z_sine;
  result->m10 = -y_cosine * z_sine;
  result->m11 = x_cosine_times_z_cosine - x_sine * y_sine_times_z_sine;
  result->m12 = z_cosine_times_x_sine + x_cosine * y_sine_times_z_sine;
  result->m20 = y_sine;
  result->m21 = -y_cosine * x_sine;
  result->m22 = x_cosine * y_cosine;

  result->m03 = result->m13 = result->m23 = result->m30 = result->m31 = result->m32 = 0.0f;
  result->m33 = 1.0f;
}

static void vkm_euler_to_quat(const vkm_vec3* euler, vkm_versor* result) {
  const float x_sine = vkm_sin(euler->x * 0.5f);
  const float x_cosine = vkm_cos(euler->x * 0.5f);
  const float y_sine = vkm_sin(euler->y * 0.5f);
  const float y_cosine = vkm_cos(euler->y * 0.5f);
  const float z_sine = vkm_sin(euler->z * 0.5f);
  const float z_cosine = vkm_cos(euler->z * 0.5f);

  *result = (vkm_quat){ {
    x_cosine * y_sine * z_sine + x_sine * y_cosine * z_cosine,
    x_cosine * y_sine * z_cosine - x_sine * y_cosine * z_sine,
    x_cosine * y_cosine * z_sine + x_sine * y_sine * z_cosine,
    x_cosine * y_cosine * z_cosine - x_sine * y_sine * z_sine,
  } };
}

static void vkm_mat4_to_mat3(const vkm_mat4* matrix, vkm_mat3* result) {
  *result = (vkm_mat3){
    .m00 = matrix->m00, .m01 = matrix->m01, .m02 = matrix->m02,
    .m10 = matrix->m10, .m11 = matrix->m11, .m12 = matrix->m12,
    .m20 = matrix->m20, .m21 = matrix->m21, .m22 = matrix->m22,
  };
}

static void vkm_mat3_to_quat(const vkm_mat3* matrix, vkm_quat* result) {
  const float trace = matrix->m00 + matrix->m11 + matrix->m22;
  if (trace >= 0.0f) {
    const float root = vkm_sqrt(1.0f + trace);
    const float inverse_root = 0.5f / root;

    *result = (vkm_quat){ {
      inverse_root * (matrix->m12 - matrix->m21),
      inverse_root * (matrix->m20 - matrix->m02),
      inverse_root * (matrix->m01 - matrix->m10),
      root * 0.5f,
    } };
  } else if (matrix->m00 >= matrix->m11 && matrix->m00 >= matrix->m22) {
    const float root = vkm_sqrt(1.0f - matrix->m11 - matrix->m22 + matrix->m00);
    const float inverse_root = 0.5f / root;

    *result = (vkm_quat){ {
      root * 0.5f,
      inverse_root * (matrix->m01 + matrix->m10),
      inverse_root * (matrix->m02 + matrix->m20),
      inverse_root * (matrix->m12 - matrix->m21),
    } };
  } else if (matrix->m11 >= matrix->m22) {
    const float root = vkm_sqrt(1.0f - matrix->m00 - matrix->m22 + matrix->m11);
    const float inverse_root = 0.5f / root;
    *result = (vkm_quat){ {
      inverse_root * (matrix->m01 + matrix->m10),
      root * 0.5f,
      inverse_root * (matrix->m12 + matrix->m21),
      inverse_root * (matrix->m20 - matrix->m02),
    } };
  } else {
    const float root = vkm_sqrt(1.0f - matrix->m00 - matrix->m11 + matrix->m22);
    const float inverse_root = 0.5f / root;

    *result = (vkm_quat){ {
      inverse_root * (matrix->m02 + matrix->m20),
      inverse_root * (matrix->m12 + matrix->m21),
      root * 0.5f,
      inverse_root * (matrix->m01 - matrix->m10),
    } };
  }
}

static void cvkm_look_basis(const vkm_vec3* z, const vkm_vec3* up, vkm_vec3* right, vkm_vec3* true_up) {
  vkm_vec3_cross(up, z, right);
  cvkm_vec3_normalize_direction(right, right);
  vkm_vec3_cross(z, right, true_up);
}

// Direction must be normalized.
static void vkm_look_rotation_lh(const vkm_vec3* direction, const vkm_vec3* up, vkm_versor* result) {
  vkm_mat3 matrix;
  matrix.columns[2] = *direction;
  cvkm_look_basis(direction, up, matrix.columns, matrix.columns + 1);
  vkm_mat3_to_quat(&matrix, result);
}

// Direction must be normalized.
static void vkm_look_rotation_rh(const vkm_vec3* direction, const vkm_vec3* up, vkm_versor* result) {
  vkm_vec3 backward;
  vkm_vec3_invert(direction, &backward);
  vkm_look_rotation_lh(&backward, up, result);
}

static void cvkm_make_view(const vkm_vec3* eye, vkm_vec3* z, const vkm_vec3* up, vkm_mat4* result) {
  vkm_vec3 right, true_up;
  cvkm_vec3_normalize_direction(z, z);
  cvkm_look_basis(z, up, &right, &true_up);

  *result = (vkm_mat4){
    .m00 = right.x, .m01 = true_up.x, .m02 = z->x,
    .m10 = right.y, .m11 = true_up.y, .m12 = z->y,
    .m20 = right.z, .m21 = true_up.z, .m22 = z->z,
    .m30 = -vkm_vec3_dot(&right, eye),
    .m31 = -vkm_vec3_dot(&true_up, eye),
    .m32 = -vkm_vec3_dot(z, eye),
    .m33 = 1.0f,
  };
}

static void vkm_look_at_lh(const vkm_vec3* eye, const vkm_vec3* target, const vkm_vec3* up, vkm_mat4* result) {
  vkm_vec3 forward;
  vkm_vec3_sub(target, eye, &forward);
  cvkm_make_view(eye, &forward, up, result);
}

static void vkm_look_at_rh(const vkm_vec3* eye, const vkm_vec3* target, const vkm_vec3* up, vkm_mat4* result) {
  vkm_vec3 backward;
  vkm_vec3_sub(eye, target, &backward);
  cvkm_make_view(eye, &backward, up, result);
}

#ifdef CVKM_LH
#define vkm_look_rotation vkm_look_rotation_lh
#define vkm_look_at vkm_look_at_lh
#else
#define vkm_look_rotation vkm_look_rotation_rh
#define vkm_look_at vkm_look_at_rh
#endif

static void vkm_quat_conjugate(const vkm_quat* quaternion, vkm_quat* result) {
  *result = (vkm_quat){ {
    -quaternion->x,
    -quaternion->y,
    -quaternion->z,
    quaternion->w,
  } };
}

static void vkm_quat_invert(const vkm_quat* quaternion, vkm_quat* result) {
  const float factor = 1.0f / vkm_quat_sqr_magnitude(quaternion);
  vkm_quat_conjugate(quaternion, result);
  for (int index = 0; index < 4; ++index) {
    result->raw[index] *= factor;
  }
}

static void vkm_quat_to_euler(const vkm_quat* quaternion, vkm_vec3* result) {
  vkm_mat4 matrix;
  vkm_quat_to_mat4(quaternion, &matrix);
  vkm_mat4_to_euler(&matrix, result);
}

static void vkm_quat_rotate_vec3(const vkm_quat* rotation, const vkm_vec3* vector, vkm_vec3* result) {
  const vkm_vec3 axis = { { rotation->x, rotation->y, rotation->z } };
  vkm_vec3 first, second;
  vkm_vec3_cross(&axis, vector, &first);
  vkm_vec3_cross(&axis, &first, &second);
  vkm_vec3_muladd_scalar(&first, rotation->w, &second);
  *result = *vector;
  vkm_vec3_muladd_scalar(&second, 2.0f / vkm_quat_sqr_magnitude(rotation), result);
}

static void vkm_transform2d_to_mat3(const vkm_transform2d* transform, vkm_mat3* result) {
  const float cosine = cosf(transform->rotation);
  const float sine = sinf(transform->rotation);
  *result = (vkm_mat3){
    .m00 = cosine * transform->scale.x, .m01 = sine * transform->scale.x,
    .m10 = -sine * transform->scale.y, .m11 = cosine * transform->scale.y,
    .m20 = transform->position.x, .m21 = transform->position.y, .m22 = 1.0f,
  };
}

static void vkm_transform3d_to_mat4(const vkm_transform3d* transform, vkm_mat4* result) {
  vkm_quat_to_mat4(&transform->rotation, result);
  vkm_scale(result, &transform->scale);
  result->m30 = transform->position.x;
  result->m31 = transform->position.y;
  result->m32 = transform->position.z;
}

static void vkm_mat3_transform_vector(const vkm_mat3* matrix, const vkm_vec2* vector, vkm_vec2* result) {
  *result = (vkm_vec2){
    .x = matrix->m00 * vector->x + matrix->m10 * vector->y,
    .y = matrix->m01 * vector->x + matrix->m11 * vector->y,
  };
}

static void vkm_mat3_transform_point(const vkm_mat3* matrix, const vkm_vec2* point, vkm_vec2* result) {
  vkm_mat3_transform_vector(matrix, point, result);
  result->x += matrix->m20;
  result->y += matrix->m21;
}

static bool vkm_mat3_project_point(const vkm_mat3* matrix, const vkm_vec2* point, vkm_vec2* result) {
  const float divisor = matrix->m02 * point->x + matrix->m12 * point->y + matrix->m22;
  if (divisor == 0.0f) {
    return false;
  }
  vkm_mat3_transform_point(matrix, point, result);
  vkm_vec2_mul_scalar(result, 1.0f / divisor, result);
  return true;
}

static void vkm_mat3_translation(const vkm_vec2* position, vkm_mat3* result) {
  *result = CVKM_MAT3_IDENTITY;
  result->m20 = position->x;
  result->m21 = position->y;
}

static void vkm_mat3_scaling(const vkm_vec2* scale, vkm_mat3* result) {
  *result = (vkm_mat3){
    .m00 = scale->x,
    .m11 = scale->y,
    .m22 = 1.0f,
  };
}

static void vkm_transform2d_compose(const vkm_transform2d* parent, const vkm_transform2d* child, vkm_mat3* result) {
  vkm_mat3 left, right;
  vkm_transform2d_to_mat3(parent, &left);
  vkm_transform2d_to_mat3(child, &right);
  vkm_mat3_mul(&left, &right, result);
}

static void vkm_mat4_transform_vector(const vkm_mat4* matrix, const vkm_vec3* vector, vkm_vec3* result) {
  *result = (vkm_vec3){
    .x = matrix->m00 * vector->x + matrix->m10 * vector->y + matrix->m20 * vector->z,
    .y = matrix->m01 * vector->x + matrix->m11 * vector->y + matrix->m21 * vector->z,
    .z = matrix->m02 * vector->x + matrix->m12 * vector->y + matrix->m22 * vector->z,
  };
}

static void vkm_mat4_transform_point(const vkm_mat4* matrix, const vkm_vec3* point, vkm_vec3* result) {
  vkm_mat4_transform_vector(matrix, point, result);
  result->x += matrix->m30;
  result->y += matrix->m31;
  result->z += matrix->m32;
}

static bool vkm_mat4_project_point(const vkm_mat4* matrix, const vkm_vec3* point, vkm_vec3* result) {
  const float divisor = matrix->m03 * point->x + matrix->m13 * point->y + matrix->m23 * point->z + matrix->m33;
  if (divisor == 0.0f) {
    return false;
  }
  vkm_mat4_transform_point(matrix, point, result);
  vkm_vec3_mul_scalar(result, 1.0f / divisor, result);
  return true;
}

static void vkm_mat4_translation(const vkm_vec3* position, vkm_mat4* result) {
  *result = CVKM_MAT4_IDENTITY;
  result->m30 = position->x;
  result->m31 = position->y;
  result->m32 = position->z;
}

static void vkm_mat4_scaling(const vkm_vec3* scale, vkm_mat4* result) {
  *result = (vkm_mat4){
    .m00 = scale->x,
    .m11 = scale->y,
    .m22 = scale->z,
    .m33 = 1.0f,
  };
}

static void vkm_transform3d_compose(const vkm_transform3d* parent, const vkm_transform3d* child, vkm_mat4* result) {
  vkm_mat4 left, right;
  vkm_transform3d_to_mat4(parent, &left);
  vkm_transform3d_to_mat4(child, &right);
  vkm_mat4_mul_transform(&left, &right, result);
}

static void vkm_mat3_rotation(float angle, vkm_mat3* result) {
  vkm_transform2d transform = CVKM_TRANSFORM2D_IDENTITY;
  transform.rotation = angle;
  vkm_transform2d_to_mat3(&transform, result);
}

static void vkm_mat4_view(const vkm_vec3* position, const vkm_quat* rotation, vkm_mat4* result) {
  vkm_quat inverse;
  vkm_quat_conjugate(rotation, &inverse);
  vkm_quat_to_mat4(&inverse, result);
  vkm_vec3 offset;
  vkm_mat4_transform_vector(result, position, &offset);
  result->m30 = -offset.x;
  result->m31 = -offset.y;
  result->m32 = -offset.z;
}

#define vkm_deg2rad(angle) _Generic(angle,\
  float: (angle) * CVKM_DEG2RAD_F,\
  double: (angle) * CVKM_DEG2RAD\
)
#define vkm_rad2deg(angle) _Generic(angle,\
  float: (angle) * CVKM_RAD2DEG_F,\
  double: (angle) * CVKM_RAD2DEG\
)

#ifdef CVKM_ENABLE_FLECS
#define CVKM_COMPONENTS(component) \
  component(vkm_bvec2, BVec2) \
  component(vkm_ubvec2, UBVec2) \
  component(vkm_svec2, SVec2) \
  component(vkm_usvec2, USVec2) \
  component(vkm_ivec2, IVec2) \
  component(vkm_uvec2, UVec2) \
  component(vkm_lvec2, LVec2) \
  component(vkm_ulvec2, ULVec2) \
  component(vkm_vec2, Vec2) \
  component(vkm_dvec2, DVec2) \
  component(vkm_bvec3, BVec3) \
  component(vkm_ubvec3, UBVec3) \
  component(vkm_svec3, SVec3) \
  component(vkm_usvec3, USVec3) \
  component(vkm_ivec3, IVec3) \
  component(vkm_uvec3, UVec3) \
  component(vkm_lvec3, LVec3) \
  component(vkm_ulvec3, ULVec3) \
  component(vkm_vec3, Vec3) \
  component(vkm_dvec3, DVec3) \
  component(vkm_bvec4, BVec4) \
  component(vkm_ubvec4, UBVec4) \
  component(vkm_svec4, SVec4) \
  component(vkm_usvec4, USVec4) \
  component(vkm_ivec4, IVec4) \
  component(vkm_uvec4, UVec4) \
  component(vkm_lvec4, LVec4) \
  component(vkm_ulvec4, ULVec4) \
  component(vkm_vec4, Vec4) \
  component(vkm_dvec4, DVec4) \
  component(vkm_mat3, Mat3) \
  component(vkm_mat4, Mat4) \
  component(vkm_quat, Quat) \
  component(vkm_versor, Versor) \
  component(vkm_position2d, Position2D) \
  component(vkm_position3d, Position3D) \
  component(vkm_position4d, Position4D) \
  component(vkm_double_position2d, DoublePosition2D) \
  component(vkm_double_position3d, DoublePosition3D) \
  component(vkm_double_position4d, DoublePosition4D) \
  component(vkm_rotation2d, Rotation2D) \
  component(vkm_rotation3d, Rotation3D) \
  component(vkm_uniform_scale, Scale) \
  component(vkm_scale2d, Scale2D) \
  component(vkm_scale3d, Scale3D) \
  component(vkm_scale4d, Scale4D) \
  component(vkm_transform2d, Transform2D) \
  component(vkm_transform3d, Transform3D) \
  component(vkm_velocity2d, Velocity2D) \
  component(vkm_velocity3d, Velocity3D) \
  component(vkm_velocity4d, Velocity4D) \
  component(vkm_acceleration2d, Acceleration2D) \
  component(vkm_acceleration3d, Acceleration3D) \
  component(vkm_acceleration4d, Acceleration4D) \
  component(vkm_force2d, Force2D) \
  component(vkm_force3d, Force3D) \
  component(vkm_force4d, Force4D) \
  component(vkm_mass, Mass) \
  component(vkm_damping, Damping) \
  component(vkm_gravity2d, Gravity2D) \
  component(vkm_gravity3d, Gravity3D) \
  component(vkm_gravity4d, Gravity4D) \
  component(vkm_gravity_scale, GravityScale)

#ifdef CVKM_FLECS_IMPLEMENTATION
#define CVKM_DECLARE_COMPONENT(type, name) ECS_COMPONENT_DECLARE(type);
#else
#define CVKM_DECLARE_COMPONENT(type, name) extern ECS_COMPONENT_DECLARE(type);
#endif
CVKM_COMPONENTS(CVKM_DECLARE_COMPONENT)
#undef CVKM_DECLARE_COMPONENT

void cvkmImport(ecs_world_t* world);

#ifdef CVKM_FLECS_IMPLEMENTATION

#define CVKM_SPAWN_ZERO_CTOR(type) static ECS_CTOR(type, ptr, {\
  *ptr = (type){ 0 };\
})

#define CVKM_SPAWN_ONE_CTOR(type) static ECS_CTOR(type, ptr, {\
  *ptr = (type){ 1 };\
})

CVKM_SPAWN_ZERO_CTOR(vkm_bvec2)
CVKM_SPAWN_ZERO_CTOR(vkm_ubvec2)
CVKM_SPAWN_ZERO_CTOR(vkm_svec2)
CVKM_SPAWN_ZERO_CTOR(vkm_usvec2)
CVKM_SPAWN_ZERO_CTOR(vkm_ivec2)
CVKM_SPAWN_ZERO_CTOR(vkm_uvec2)
CVKM_SPAWN_ZERO_CTOR(vkm_lvec2)
CVKM_SPAWN_ZERO_CTOR(vkm_ulvec2)
CVKM_SPAWN_ZERO_CTOR(vkm_vec2)
CVKM_SPAWN_ZERO_CTOR(vkm_dvec2)
CVKM_SPAWN_ZERO_CTOR(vkm_bvec3)
CVKM_SPAWN_ZERO_CTOR(vkm_ubvec3)
CVKM_SPAWN_ZERO_CTOR(vkm_svec3)
CVKM_SPAWN_ZERO_CTOR(vkm_usvec3)
CVKM_SPAWN_ZERO_CTOR(vkm_ivec3)
CVKM_SPAWN_ZERO_CTOR(vkm_uvec3)
CVKM_SPAWN_ZERO_CTOR(vkm_lvec3)
CVKM_SPAWN_ZERO_CTOR(vkm_ulvec3)
CVKM_SPAWN_ZERO_CTOR(vkm_vec3)
CVKM_SPAWN_ZERO_CTOR(vkm_dvec3)
CVKM_SPAWN_ZERO_CTOR(vkm_bvec4)
CVKM_SPAWN_ZERO_CTOR(vkm_ubvec4)
CVKM_SPAWN_ZERO_CTOR(vkm_svec4)
CVKM_SPAWN_ZERO_CTOR(vkm_usvec4)
CVKM_SPAWN_ZERO_CTOR(vkm_ivec4)
CVKM_SPAWN_ZERO_CTOR(vkm_uvec4)
CVKM_SPAWN_ZERO_CTOR(vkm_lvec4)
CVKM_SPAWN_ZERO_CTOR(vkm_ulvec4)
CVKM_SPAWN_ZERO_CTOR(vkm_vec4)
CVKM_SPAWN_ZERO_CTOR(vkm_dvec4)
CVKM_SPAWN_ZERO_CTOR(vkm_position2d)
CVKM_SPAWN_ZERO_CTOR(vkm_position3d)
CVKM_SPAWN_ZERO_CTOR(vkm_position4d)
CVKM_SPAWN_ZERO_CTOR(vkm_double_position2d)
CVKM_SPAWN_ZERO_CTOR(vkm_double_position3d)
CVKM_SPAWN_ZERO_CTOR(vkm_double_position4d)
CVKM_SPAWN_ZERO_CTOR(vkm_acceleration2d)
CVKM_SPAWN_ZERO_CTOR(vkm_acceleration3d)
CVKM_SPAWN_ZERO_CTOR(vkm_acceleration4d)
CVKM_SPAWN_ZERO_CTOR(vkm_force2d)
CVKM_SPAWN_ZERO_CTOR(vkm_force3d)
CVKM_SPAWN_ZERO_CTOR(vkm_force4d)
CVKM_SPAWN_ZERO_CTOR(vkm_rotation2d)
CVKM_SPAWN_ZERO_CTOR(vkm_velocity2d)
CVKM_SPAWN_ZERO_CTOR(vkm_velocity3d)
CVKM_SPAWN_ZERO_CTOR(vkm_velocity4d)
CVKM_SPAWN_ONE_CTOR(vkm_mass)
CVKM_SPAWN_ONE_CTOR(vkm_gravity_scale)

ECS_CTOR(vkm_mat3, ptr, {
  *ptr = CVKM_MAT3_IDENTITY;
})

ECS_CTOR(vkm_mat4, ptr, {
  *ptr = CVKM_MAT4_IDENTITY;
})

ECS_CTOR(vkm_quat, ptr, {
  *ptr = CVKM_QUAT_IDENTITY;
})

ECS_CTOR(vkm_versor, ptr, {
  *ptr = CVKM_QUAT_IDENTITY;
})

ECS_CTOR(vkm_rotation3d, ptr, {
  *ptr = CVKM_QUAT_IDENTITY;
})

ECS_CTOR(vkm_uniform_scale, ptr, {
  *ptr = 1.0f;
})

ECS_CTOR(vkm_scale2d, ptr, {
  *ptr = (vkm_scale2d){ { 1.0f, 1.0f } };
})

ECS_CTOR(vkm_scale3d, ptr, {
  *ptr = (vkm_scale3d){ { 1.0f, 1.0f, 1.0f } };
})

ECS_CTOR(vkm_scale4d, ptr, {
  *ptr = (vkm_scale4d){ { 1.0f, 1.0f, 1.0f, 1.0f } };
})

ECS_CTOR(vkm_transform2d, ptr, {
  *ptr = CVKM_TRANSFORM2D_IDENTITY;
})

ECS_CTOR(vkm_transform3d, ptr, {
  *ptr = CVKM_TRANSFORM3D_IDENTITY;
})

ECS_CTOR(vkm_damping, ptr, {
  *ptr = 0.999f;
})

ECS_CTOR(vkm_gravity2d, ptr, {
  *ptr = (vkm_vec2){ { 0.0f, -9.80665f } };
})

ECS_CTOR(vkm_gravity3d, ptr, {
  *ptr = (vkm_vec3){ { 0.0f, -9.80665f, 0.0f } };
})

ECS_CTOR(vkm_gravity4d, ptr, {
  *ptr = (vkm_vec4){ { 0.0f, -9.80665f, 0.0f, 0.0f } };
})

#define CVKM_MEMBER(member, member_type, struct_type, unit_) {\
  .name = #member,\
  .type = ecs_id(member_type),\
  .offset = offsetof(struct_type, member),\
  .unit = unit_,\
}

#define CVKM_VEC2_COMPONENT(struct_type, member_type, unit_) \
  ecs_struct(\
    world,\
    {\
      .entity = ecs_id(struct_type),\
      .members = {\
        CVKM_MEMBER(x, member_type, struct_type, unit_),\
        CVKM_MEMBER(y, member_type, struct_type, unit_),\
      },\
    }\
  )

#define CVKM_VEC3_COMPONENT(struct_type, member_type, unit_) \
  ecs_struct(\
    world,\
    {\
      .entity = ecs_id(struct_type),\
      .members = {\
        CVKM_MEMBER(x, member_type, struct_type, unit_),\
        CVKM_MEMBER(y, member_type, struct_type, unit_),\
        CVKM_MEMBER(z, member_type, struct_type, unit_),\
      },\
    }\
  )

#define CVKM_VEC4_COMPONENT(struct_type, member_type, unit_) \
  ecs_struct(\
    world,\
    {\
      .entity = ecs_id(struct_type),\
      .members = {\
        CVKM_MEMBER(x, member_type, struct_type, unit_),\
        CVKM_MEMBER(y, member_type, struct_type, unit_),\
        CVKM_MEMBER(z, member_type, struct_type, unit_),\
        CVKM_MEMBER(w, member_type, struct_type, unit_),\
      },\
    }\
  )

#define CVKM_MAT4_COMPONENT(struct_type, member_type) \
  ecs_struct(\
    world,\
    {\
      .entity = ecs_id(struct_type),\
      .members = {\
        CVKM_MEMBER(m00, member_type, struct_type, 0),\
        CVKM_MEMBER(m01, member_type, struct_type, 0),\
        CVKM_MEMBER(m02, member_type, struct_type, 0),\
        CVKM_MEMBER(m03, member_type, struct_type, 0),\
        CVKM_MEMBER(m10, member_type, struct_type, 0),\
        CVKM_MEMBER(m11, member_type, struct_type, 0),\
        CVKM_MEMBER(m12, member_type, struct_type, 0),\
        CVKM_MEMBER(m13, member_type, struct_type, 0),\
        CVKM_MEMBER(m20, member_type, struct_type, 0),\
        CVKM_MEMBER(m21, member_type, struct_type, 0),\
        CVKM_MEMBER(m22, member_type, struct_type, 0),\
        CVKM_MEMBER(m23, member_type, struct_type, 0),\
        CVKM_MEMBER(m30, member_type, struct_type, 0),\
        CVKM_MEMBER(m31, member_type, struct_type, 0),\
        CVKM_MEMBER(m32, member_type, struct_type, 0),\
        CVKM_MEMBER(m33, member_type, struct_type, 0),\
      },\
    }\
  )

void cvkmImport(ecs_world_t* world) {
  ECS_MODULE(world, cvkm);
  ECS_IMPORT(world, FlecsUnits);

  // Preserve the C symbol for bindings and expose the PascalCase name in queries.
#define CVKM_REGISTER_COMPONENT(type, name) \
  ECS_COMPONENT_DEFINE(world, type); \
  ecs_set_name(world, ecs_id(type), #name);
  CVKM_COMPONENTS(CVKM_REGISTER_COMPONENT)
#undef CVKM_REGISTER_COMPONENT

  CVKM_VEC2_COMPONENT(vkm_bvec2, ecs_i8_t, 0);
  CVKM_VEC2_COMPONENT(vkm_ubvec2, ecs_u8_t, 0);
  CVKM_VEC2_COMPONENT(vkm_svec2, ecs_i16_t, 0);
  CVKM_VEC2_COMPONENT(vkm_usvec2, ecs_u16_t, 0);
  CVKM_VEC2_COMPONENT(vkm_ivec2, ecs_i32_t, 0);
  CVKM_VEC2_COMPONENT(vkm_uvec2, ecs_u32_t, 0);
  CVKM_VEC2_COMPONENT(vkm_lvec2, ecs_i64_t, 0);
  CVKM_VEC2_COMPONENT(vkm_ulvec2, ecs_u64_t, 0);
  CVKM_VEC2_COMPONENT(vkm_vec2, ecs_f32_t, 0);
  CVKM_VEC2_COMPONENT(vkm_dvec2, ecs_f64_t, 0);
  CVKM_VEC3_COMPONENT(vkm_bvec3, ecs_i8_t, 0);
  CVKM_VEC3_COMPONENT(vkm_ubvec3, ecs_u8_t, 0);
  CVKM_VEC3_COMPONENT(vkm_svec3, ecs_i16_t, 0);
  CVKM_VEC3_COMPONENT(vkm_usvec3, ecs_u16_t, 0);
  CVKM_VEC3_COMPONENT(vkm_ivec3, ecs_i32_t, 0);
  CVKM_VEC3_COMPONENT(vkm_uvec3, ecs_u32_t, 0);
  CVKM_VEC3_COMPONENT(vkm_lvec3, ecs_i64_t, 0);
  CVKM_VEC3_COMPONENT(vkm_ulvec3, ecs_u64_t, 0);
  CVKM_VEC3_COMPONENT(vkm_vec3, ecs_f32_t, 0);
  CVKM_VEC3_COMPONENT(vkm_dvec3, ecs_f64_t, 0);
  CVKM_VEC4_COMPONENT(vkm_bvec4, ecs_i8_t, 0);
  CVKM_VEC4_COMPONENT(vkm_ubvec4, ecs_u8_t, 0);
  CVKM_VEC4_COMPONENT(vkm_svec4, ecs_i16_t, 0);
  CVKM_VEC4_COMPONENT(vkm_usvec4, ecs_u16_t, 0);
  CVKM_VEC4_COMPONENT(vkm_ivec4, ecs_i32_t, 0);
  CVKM_VEC4_COMPONENT(vkm_uvec4, ecs_u32_t, 0);
  CVKM_VEC4_COMPONENT(vkm_lvec4, ecs_i64_t, 0);
  CVKM_VEC4_COMPONENT(vkm_ulvec4, ecs_u64_t, 0);
  CVKM_VEC4_COMPONENT(vkm_vec4, ecs_f32_t, 0);
  CVKM_VEC4_COMPONENT(vkm_dvec4, ecs_f64_t, 0);
  ecs_struct(
    world,
    {
      .entity = ecs_id(vkm_mat3),
      .members = {
        CVKM_MEMBER(m00, ecs_f32_t, vkm_mat3, 0),
        CVKM_MEMBER(m01, ecs_f32_t, vkm_mat3, 0),
        CVKM_MEMBER(m02, ecs_f32_t, vkm_mat3, 0),
        CVKM_MEMBER(m10, ecs_f32_t, vkm_mat3, 0),
        CVKM_MEMBER(m11, ecs_f32_t, vkm_mat3, 0),
        CVKM_MEMBER(m12, ecs_f32_t, vkm_mat3, 0),
        CVKM_MEMBER(m20, ecs_f32_t, vkm_mat3, 0),
        CVKM_MEMBER(m21, ecs_f32_t, vkm_mat3, 0),
        CVKM_MEMBER(m22, ecs_f32_t, vkm_mat3, 0),
      },
    }
  );
  CVKM_MAT4_COMPONENT(vkm_mat4, ecs_f32_t);
  CVKM_VEC4_COMPONENT(vkm_quat, ecs_f32_t, 0);
  ecs_add_pair(world, ecs_id(vkm_versor), EcsIsA, ecs_id(vkm_quat));
  CVKM_VEC2_COMPONENT(vkm_position2d, ecs_f32_t, EcsMeters);
  CVKM_VEC3_COMPONENT(vkm_position3d, ecs_f32_t, EcsMeters);
  CVKM_VEC4_COMPONENT(vkm_position4d, ecs_f32_t, EcsMeters);
  CVKM_VEC2_COMPONENT(vkm_double_position2d, ecs_f64_t, EcsMeters);
  CVKM_VEC3_COMPONENT(vkm_double_position3d, ecs_f64_t, EcsMeters);
  CVKM_VEC4_COMPONENT(vkm_double_position4d, ecs_f64_t, EcsMeters);
  ecs_add_pair(world, ecs_id(vkm_rotation2d), EcsIsA, EcsRadians);
  ecs_add_pair(world, ecs_id(vkm_rotation3d), EcsIsA, ecs_id(vkm_versor));
  ecs_add_pair(world, ecs_id(vkm_uniform_scale), EcsIsA, EcsF32);
  ecs_add_pair(world, ecs_id(vkm_scale2d), EcsIsA, ecs_id(vkm_vec2));
  ecs_add_pair(world, ecs_id(vkm_scale3d), EcsIsA, ecs_id(vkm_vec3));
  ecs_add_pair(world, ecs_id(vkm_scale4d), EcsIsA, ecs_id(vkm_vec4));
  ecs_struct(world, {
    .entity = ecs_id(vkm_transform2d),
    .members = {
      CVKM_MEMBER(position, vkm_position2d, vkm_transform2d, 0),
      CVKM_MEMBER(rotation, ecs_f32_t, vkm_transform2d, EcsRadians),
      CVKM_MEMBER(scale, vkm_vec2, vkm_transform2d, 0),
    },
  });
  ecs_struct(world, {
    .entity = ecs_id(vkm_transform3d),
    .members = {
      CVKM_MEMBER(position, vkm_position3d, vkm_transform3d, 0),
      CVKM_MEMBER(rotation, vkm_quat, vkm_transform3d, 0),
      CVKM_MEMBER(scale, vkm_vec3, vkm_transform3d, 0),
    },
  });
  CVKM_VEC2_COMPONENT(vkm_velocity2d, ecs_f32_t, EcsMetersPerSecond);
  CVKM_VEC3_COMPONENT(vkm_velocity3d, ecs_f32_t, EcsMetersPerSecond);
  CVKM_VEC4_COMPONENT(vkm_velocity4d, ecs_f32_t, EcsMetersPerSecond);
  CVKM_VEC2_COMPONENT(vkm_acceleration2d, ecs_f32_t, 0);
  CVKM_VEC3_COMPONENT(vkm_acceleration3d, ecs_f32_t, 0);
  CVKM_VEC4_COMPONENT(vkm_acceleration4d, ecs_f32_t, 0);
  CVKM_VEC2_COMPONENT(vkm_force2d, ecs_f32_t, EcsNewton);
  CVKM_VEC3_COMPONENT(vkm_force3d, ecs_f32_t, EcsNewton);
  CVKM_VEC4_COMPONENT(vkm_force4d, ecs_f32_t, EcsNewton);
  ecs_add_pair(world, ecs_id(vkm_mass), EcsIsA, EcsKiloGrams);
  ecs_primitive(world, { .entity = ecs_id(vkm_damping), .kind = EcsF32 });
  ecs_add_pair(world, ecs_id(vkm_gravity2d), EcsIsA, ecs_id(vkm_acceleration2d));
  ecs_add_pair(world, ecs_id(vkm_gravity3d), EcsIsA, ecs_id(vkm_acceleration3d));
  ecs_add_pair(world, ecs_id(vkm_gravity4d), EcsIsA, ecs_id(vkm_acceleration4d));
  ecs_primitive(world, { .entity = ecs_id(vkm_gravity_scale), .kind = EcsF32 });

#define CVKM_SET_CTOR(type, name) ecs_set_hooks(world, type, { .ctor = ecs_ctor(type) });
  CVKM_COMPONENTS(CVKM_SET_CTOR)
#undef CVKM_SET_CTOR
}

#undef CVKM_FLECS_IMPLEMENTATION
#endif
#undef CVKM_COMPONENTS
#endif

#if !defined(_MSC_VER) || defined(__clang__)
#pragma GCC diagnostic pop
#endif
#endif
