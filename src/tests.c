#include <float.h>
#include <stdint.h>

#define CVKM_FLECS_IMPLEMENTATION
#include <cvkm.h>
#include <flecs.h>
#include <munit.h>

static double random_component(int limit, bool signed_type) {
  const double value = 1.0 + munit_rand_double() * (limit - 1);
  return signed_type && munit_rand_int_range(0, 1) ? -value : value;
}

// Keep divisors nonzero and leave room for three products in a dot product.
#define RANDOM_COMPONENT(type) ((type)random_component(\
  _Generic((type)0,\
    int8_t: 6,\
    uint8_t: 9,\
    int16_t: 100,\
    uint16_t: 100,\
    int32_t: 10000,\
    uint32_t: 30000,\
    default: 1000000\
  ),\
  _Generic((type)0,\
    uint8_t: false,\
    uint16_t: false,\
    uint32_t: false,\
    uint64_t: false,\
    default: true\
  )\
))

#define RANDOM_VEC3(vec_type, scalar_type, n)\
  const scalar_type x##n = RANDOM_COMPONENT(scalar_type);\
  const scalar_type y##n = RANDOM_COMPONENT(scalar_type);\
  const scalar_type z##n = RANDOM_COMPONENT(scalar_type);\
  vec_type vec##n = { { x##n, y##n, z##n } }

#define INITIALIZE_TWO_VEC3(vec_type, scalar_type)\
  RANDOM_VEC3(vec_type, scalar_type, 1);\
  RANDOM_VEC3(vec_type, scalar_type, 2);\
\
  vec_type result

#define CVKM_VEC3_TEST(vec_type, scalar_type, assertion, operation, operator) static MunitResult vec_type##_##operation(\
  const MunitParameter* params,\
  void* userdata\
) {\
  (void)params;\
  (void)userdata;\
  INITIALIZE_TWO_VEC3(vkm_##vec_type, scalar_type);\
\
  vkm_##operation(&vec1, &vec2, &result);\
\
  munit_assert_##assertion(result.x, ==, x1 operator x2);\
  munit_assert_##assertion(result.y, ==, y1 operator y2);\
  munit_assert_##assertion(result.z, ==, z1 operator z2);\
\
  return MUNIT_OK;\
}

#define CVKM_VEC3_SCALAR_TEST(vec_type, scalar_type, assertion, operation, operator)\
static MunitResult vec_type##_##operation##_scalar(\
  const MunitParameter* params,\
  void* userdata\
) {\
  (void)params;\
  (void)userdata;\
  RANDOM_VEC3(vkm_##vec_type, scalar_type, 1);\
  const scalar_type scalar = RANDOM_COMPONENT(scalar_type);\
\
  vkm_##operation(&vec1, scalar, &vec1);\
\
  munit_assert_##assertion(vec1.x, ==, x1 operator scalar);\
  munit_assert_##assertion(vec1.y, ==, y1 operator scalar);\
  munit_assert_##assertion(vec1.z, ==, z1 operator scalar);\
\
  return MUNIT_OK;\
}

#define CVKM_VEC3_ALL_TESTS(vec_type, scalar_type, assertion) CVKM_VEC3_TEST(vec_type, scalar_type, assertion, add, +)\
  CVKM_VEC3_TEST(vec_type, scalar_type, assertion, sub, -)\
  CVKM_VEC3_TEST(vec_type, scalar_type, assertion, mul, *)\
  CVKM_VEC3_TEST(vec_type, scalar_type, assertion, div, /)\
  CVKM_VEC3_SCALAR_TEST(vec_type, scalar_type, assertion, mul, *)\
  CVKM_VEC3_SCALAR_TEST(vec_type, scalar_type, assertion, div, /)

CVKM_VEC3_ALL_TESTS(bvec3, int8_t, int8)
CVKM_VEC3_ALL_TESTS(ubvec3, uint8_t, uint8)
CVKM_VEC3_ALL_TESTS(svec3, int16_t, int16)
CVKM_VEC3_ALL_TESTS(usvec3, uint16_t, uint16)
CVKM_VEC3_ALL_TESTS(ivec3, int32_t, int32)
CVKM_VEC3_ALL_TESTS(uvec3, uint32_t, uint32)
CVKM_VEC3_ALL_TESTS(lvec3, int64_t, int64)
CVKM_VEC3_ALL_TESTS(ulvec3, uint64_t, uint64)
CVKM_VEC3_ALL_TESTS(vec3, float, float)
CVKM_VEC3_ALL_TESTS(dvec3, double, double)

#define CVKM_VEC3_MISC_OPERATIONS_TEST_FOR_UNSIGNED_INTS(vec_type, scalar_type, assertion) static MunitResult vec_type##_dot(\
  const MunitParameter* params,\
  void* userdata\
) {\
  (void)params;\
  (void)userdata;\
  RANDOM_VEC3(vkm_##vec_type, scalar_type, 1);\
  RANDOM_VEC3(vkm_##vec_type, scalar_type, 2);\
\
  munit_assert_##assertion(vkm_dot(&vec1, &vec2), ==, vec1.x * vec2.x + vec1.y * vec2.y + vec1.z * vec2.z);\
\
  return MUNIT_OK;\
}\
\
static MunitResult vec_type##_cross(\
  const MunitParameter* params,\
  void* userdata\
) {\
  (void)params;\
  (void)userdata;\
  RANDOM_VEC3(vkm_##vec_type, scalar_type, 1);\
  RANDOM_VEC3(vkm_##vec_type, scalar_type, 2);\
\
  vkm_##vec_type result;\
  vkm_cross(&vec1, &vec2, &result);\
\
  munit_assert_##assertion(result.x, ==, vec1.y * vec2.z - vec1.z * vec2.y);\
  munit_assert_##assertion(result.y, ==, vec1.z * vec2.x - vec1.x * vec2.z);\
  munit_assert_##assertion(result.z, ==, vec1.x * vec2.y - vec1.y * vec2.x);\
\
  return MUNIT_OK;\
}\
\
static MunitResult vec_type##_sqr_magnitude(\
  const MunitParameter* params,\
  void* userdata\
) {\
  (void)params;\
  (void)userdata;\
  RANDOM_VEC3(vkm_##vec_type, scalar_type, 1);\
\
  const scalar_type sqr_magnitude = vkm_sqr_magnitude(&vec1);\
  munit_assert_##assertion(sqr_magnitude, ==, x1 * x1 + y1 * y1 + z1 * z1);\
\
  return MUNIT_OK;\
}\
\
static MunitResult vec_type##_magnitude(const MunitParameter* params, void* userdata) {\
  (void)params;\
  (void)userdata;\
  RANDOM_VEC3(vkm_##vec_type, scalar_type, 1);\
\
  const scalar_type sqr_magnitude = vkm_sqr_magnitude(&vec1);\
  const scalar_type magnitude = vkm_magnitude(&vec1);\
  munit_assert_##assertion(sqr_magnitude, ==, x1 * x1 + y1 * y1 + z1 * z1);\
  munit_assert_##assertion(magnitude, ==, vkm_sqrt((scalar_type)(x1 * x1 + y1 * y1 + z1 * z1)));\
  munit_assert_##assertion(vkm_sqrt(sqr_magnitude), ==, magnitude);\
\
  return MUNIT_OK;\
}\
\
static MunitResult vec_type##_clear(const MunitParameter* params, void* userdata) {\
  (void)params;\
  (void)userdata;\
  RANDOM_VEC3(vkm_##vec_type, scalar_type, 1);\
\
  vkm_clear(&vec1);\
  munit_assert_##assertion(vec1.x, ==, (scalar_type)0);\
  munit_assert_##assertion(vec1.y, ==, (scalar_type)0);\
  munit_assert_##assertion(vec1.z, ==, (scalar_type)0);\
\
  return MUNIT_OK;\
}

#define CVKM_VEC3_INVERT_TEST(vec_type, scalar_type, assertion) static MunitResult vec_type##_invert(\
  const MunitParameter* params,\
  void* userdata\
) {\
  (void)params;\
  (void)userdata;\
  RANDOM_VEC3(vkm_##vec_type, scalar_type, 1);\
  vkm_##vec_type result;\
\
  vkm_invert(&vec1, &result);\
  munit_assert_##assertion(result.x, ==, -vec1.x);\
  munit_assert_##assertion(result.y, ==, -vec1.y);\
  munit_assert_##assertion(result.z, ==, -vec1.z);\
\
  return MUNIT_OK;\
}

#define CVKM_VEC3_NORMALIZE_TEST(vec_type, scalar_type) static MunitResult vec_type##_normalize(\
  const MunitParameter* params,\
  void* userdata\
) {\
  (void)params;\
  (void)userdata;\
  RANDOM_VEC3(vkm_##vec_type, scalar_type, 1);\
\
  const scalar_type magnitude = vkm_magnitude(&vec1);\
  const scalar_type tolerance = 2 * _Generic((scalar_type)0, float: FLT_EPSILON, double: DBL_EPSILON);\
  vkm_normalize(&vec1, &vec1);\
  munit_assert_##scalar_type(vkm_abs(vec1.x - x1 / magnitude), <=, tolerance);\
  munit_assert_##scalar_type(vkm_abs(vec1.y - y1 / magnitude), <=, tolerance);\
  munit_assert_##scalar_type(vkm_abs(vec1.z - z1 / magnitude), <=, tolerance);\
\
  return MUNIT_OK;\
}

#define CVKM_VEC3_MISC_OPERATIONS_TEST_FOR_INTS(vec_type, scalar_type, assertion)\
  CVKM_VEC3_MISC_OPERATIONS_TEST_FOR_UNSIGNED_INTS(vec_type, scalar_type, assertion)\
  CVKM_VEC3_INVERT_TEST(vec_type, scalar_type, assertion)

#define CVKM_VEC3_MISC_OPERATIONS_TEST(vec_type, scalar_type, assertion)\
  CVKM_VEC3_MISC_OPERATIONS_TEST_FOR_INTS(vec_type, scalar_type, assertion)\
  CVKM_VEC3_NORMALIZE_TEST(vec_type, scalar_type)

CVKM_VEC3_MISC_OPERATIONS_TEST_FOR_INTS(bvec3, int8_t, int8)
CVKM_VEC3_MISC_OPERATIONS_TEST_FOR_UNSIGNED_INTS(ubvec3, uint8_t, uint8)
CVKM_VEC3_MISC_OPERATIONS_TEST_FOR_INTS(svec3, int16_t, int16)
CVKM_VEC3_MISC_OPERATIONS_TEST_FOR_UNSIGNED_INTS(usvec3, uint16_t, uint16)
CVKM_VEC3_MISC_OPERATIONS_TEST_FOR_INTS(ivec3, int32_t, int32)
CVKM_VEC3_MISC_OPERATIONS_TEST_FOR_UNSIGNED_INTS(uvec3, uint32_t, uint32)
CVKM_VEC3_MISC_OPERATIONS_TEST_FOR_INTS(lvec3, int64_t, int64)
CVKM_VEC3_MISC_OPERATIONS_TEST_FOR_UNSIGNED_INTS(ulvec3, uint64_t, uint64)
CVKM_VEC3_MISC_OPERATIONS_TEST(vec3, float, float)
CVKM_VEC3_MISC_OPERATIONS_TEST(dvec3, double, double)

#define CVKM_VEC3_LOGICAL_OPERATION_TEST(vec_type, scalar_type, operation, operator)\
static MunitResult vec_type##_##operation(\
  const MunitParameter* params,\
  void* userdata\
) {\
  (void)params;\
  (void)userdata;\
  RANDOM_VEC3(vkm_##vec_type, scalar_type, 1);\
  RANDOM_VEC3(vkm_##vec_type, scalar_type, 2);\
\
  munit_assert(\
    vkm_##operation(&vec1, &vec2) == (vec1.x operator vec2.x && vec1.y operator vec2.y && vec1.z operator vec2.z)\
  );\
\
  return MUNIT_OK;\
}

#define CVKM_VEC3_LOGICAL_OPERATION_TEST_ALL(vec_type, scalar_type) \
  CVKM_VEC3_LOGICAL_OPERATION_TEST(vec_type, scalar_type, eq, ==)\
  CVKM_VEC3_LOGICAL_OPERATION_TEST(vec_type, scalar_type, lt, <)\
  CVKM_VEC3_LOGICAL_OPERATION_TEST(vec_type, scalar_type, gt, >)\
  CVKM_VEC3_LOGICAL_OPERATION_TEST(vec_type, scalar_type, le, <=)\
  CVKM_VEC3_LOGICAL_OPERATION_TEST(vec_type, scalar_type, ge, >=)

CVKM_VEC3_LOGICAL_OPERATION_TEST_ALL(bvec3, int8_t)
CVKM_VEC3_LOGICAL_OPERATION_TEST_ALL(ubvec3, uint8_t)
CVKM_VEC3_LOGICAL_OPERATION_TEST_ALL(svec3, int16_t)
CVKM_VEC3_LOGICAL_OPERATION_TEST_ALL(usvec3, uint16_t)
CVKM_VEC3_LOGICAL_OPERATION_TEST_ALL(ivec3, int32_t)
CVKM_VEC3_LOGICAL_OPERATION_TEST_ALL(uvec3, uint32_t)
CVKM_VEC3_LOGICAL_OPERATION_TEST_ALL(lvec3, int64_t)
CVKM_VEC3_LOGICAL_OPERATION_TEST_ALL(ulvec3, uint64_t)
CVKM_VEC3_LOGICAL_OPERATION_TEST_ALL(vec3, float)
CVKM_VEC3_LOGICAL_OPERATION_TEST_ALL(dvec3, double)

static MunitResult translate(const MunitParameter* params, void* userdata) {
  (void)params;
  (void)userdata;

  RANDOM_VEC3(vkm_vec3, float, 1);

  vkm_mat4 transform = CVKM_MAT4_IDENTITY;
  vkm_translate(&transform, &vec1);

  munit_assert_float(transform.raw[12], ==, x1);
  munit_assert_float(transform.raw[13], ==, y1);
  munit_assert_float(transform.raw[14], ==, z1);

  return MUNIT_OK;
}

static void assert_mat4_close(const vkm_mat4* actual, const vkm_mat4* expected) {
  for (int i = 0; i < 16; ++i) {
    munit_assert_float(fabsf(actual->raw[i] - expected->raw[i]), <=, 1e-5f);
  }
}

static vkm_mat4 reference_mat4_product(const vkm_mat4* a, const vkm_mat4* b) {
  vkm_mat4 result = { .raw = { 0 } };
  for (int column = 0; column < 4; ++column) {
    for (int row = 0; row < 4; ++row) {
      for (int k = 0; k < 4; ++k) {
        result.raw[column * 4 + row] += a->raw[k * 4 + row] * b->raw[column * 4 + k];
      }
    }
  }
  return result;
}

static MunitResult matrix_products(const MunitParameter* params, void* userdata) {
  (void)params;
  (void)userdata;
  const vkm_mat4 a = { .raw = {
     2, -3,  4, 1,
     5,  2, -1, 3,
    -2,  6,  2, 3,
     1,  2,  0, 1,
  } };
  const vkm_mat4 b = { .raw = {
    1, 2, 3, 1,
    2, 1, 4, 2,
    3, 4, 2, 1,
    4, 5, 6, 1,
  } };
  vkm_mat4 expected = reference_mat4_product(&a, &b);
  vkm_mat4 result = a;
  vkm_mul(&result, &b, &result);
  assert_mat4_close(&result, &expected);
  result = b;
  vkm_mul(&a, &result, &result);
  assert_mat4_close(&result, &expected);
  const vkm_mat4 identity = CVKM_MAT4_IDENTITY;
  vkm_mul(&a, &identity, &result);
  assert_mat4_close(&result, &a);

  vkm_mat4 transform = b;
  transform.m03 = transform.m13 = transform.m23 = 0.0f;
  expected = reference_mat4_product(&a, &transform);
  vkm_mat4_mul_transform(&a, &transform, &result);
  assert_mat4_close(&result, &expected);

  transform.m30 = transform.m31 = transform.m32 = 0.0f;
  expected = reference_mat4_product(&a, &transform);
  vkm_mat4_mul_rotation(&a, &b, &result);
  assert_mat4_close(&result, &expected);
  return MUNIT_OK;
}

static MunitResult matrix_inverse(const MunitParameter* params, void* userdata) {
  (void)params;
  (void)userdata;
  const vkm_mat4 matrix = { .raw = {
     2, -3,  4, 1,
     5,  2, -1, 3,
    -2,  6,  2, 3,
     1,  2,  0, 1,
  } };
  const vkm_mat4 identity = CVKM_MAT4_IDENTITY;
  vkm_mat4 inverse = matrix;
  vkm_invert(&inverse, &inverse);
  const vkm_mat4 product = reference_mat4_product(&matrix, &inverse);
  assert_mat4_close(&product, &identity);

  const vkm_mat4 transform = { .raw = {
    2.0f, 1.0f, 0.0f, 0.0f,
    0.5f, 3.0f, 0.0f, 0.0f,
    0.0f, 1.0f, -4.0f, 0.0f,
    5.0f, 6.0f, 7.0f, 1.0f,
  } };
  inverse = transform;
  vkm_invert(&inverse, &inverse);
  const vkm_mat4 transform_product = reference_mat4_product(&inverse, &transform);
  assert_mat4_close(&transform_product, &identity);

  vkm_mat4 projection;
  vkm_perspective(CVKM_PI_4_F, 1.6f, 0.1f, 500.0f, &projection);
  vkm_invert(&projection, &inverse);
  const vkm_mat4 projection_product = reference_mat4_product(&projection, &inverse);
  assert_mat4_close(&projection_product, &identity);
  return MUNIT_OK;
}

static MunitResult rotation_conversions(const MunitParameter* params, void* userdata) {
  (void)params;
  (void)userdata;
  const vkm_vec3 axis = { { 1.0f, -2.0f, 4.0f } };
  const vkm_mat4 identity = CVKM_MAT4_IDENTITY;
  vkm_mat4 matrix, from_quat;
  vkm_quat quaternion;
  vkm_make_rotation(1.2f, &axis, &matrix);
  vkm_make_rotation(1.2f, &axis, &quaternion);
  vkm_quat_to_mat4(&quaternion, &from_quat);
  assert_mat4_close(&matrix, &from_quat);
  munit_assert_float(fabsf(vkm_magnitude(&quaternion) - 1.0f), <=, 1e-6f);

  const vkm_quat scaled_quaternion = { {
    3.0f * quaternion.x,
    3.0f * quaternion.y,
    3.0f * quaternion.z,
    3.0f * quaternion.w,
  } };
  vkm_quat_to_mat4(&scaled_quaternion, &from_quat);
  assert_mat4_close(&matrix, &from_quat);

  const vkm_vec3 second_axis = CVKM_VEC3_UP;
  vkm_quat second;
  vkm_make_rotation(-0.6f, &second_axis, &second);
  vkm_mat4 second_rotation;
  vkm_quat_to_mat4(&second, &second_rotation);
  const vkm_mat4 expected_product = reference_mat4_product(&from_quat, &second_rotation);
  vkm_mul(&quaternion, &second, &quaternion);
  vkm_quat_to_mat4(&quaternion, &from_quat);
  assert_mat4_close(&from_quat, &expected_product);

  vkm_make_rotation(0.0f, &axis, &quaternion);
  munit_assert_float(quaternion.w, ==, 1.0f);
  vkm_make_rotation(0.0f, &axis, &matrix);
  assert_mat4_close(&matrix, &identity);

  const vkm_vec3 angles[] = {
    { { 0, 0, CVKM_PI_2_F } },
    { { 0.7f, -0.3f, 1.2f } },
    { { 0.2f, CVKM_PI_2_F, 0.4f } },
    { { 0.2f, -CVKM_PI_2_F, 0.4f } },
  };
  for (size_t i = 0; i < sizeof(angles) / sizeof(*angles); ++i) {
    vkm_euler_to_quat(&angles[i], &quaternion);
    vkm_quat_to_mat4(&quaternion, &from_quat);
    vkm_euler_to_mat4(&angles[i], &matrix);
    assert_mat4_close(&matrix, &from_quat);
    vkm_vec3 recovered;
    vkm_mat4_to_euler(&matrix, &recovered);
    vkm_euler_to_quat(&recovered, &quaternion);
    vkm_quat_to_mat4(&quaternion, &from_quat);
    assert_mat4_close(&matrix, &from_quat);
  }
  const vkm_vec3 z_axis = { { 0, 0, 1 } };
  vkm_make_rotation(CVKM_PI_2_F, &z_axis, &matrix);
  vkm_euler_to_quat(&angles[0], &quaternion);
  vkm_quat_to_mat4(&quaternion, &from_quat);
  assert_mat4_close(&matrix, &from_quat);

  const vkm_vec3 gimbal_lock = { { 0.2f, CVKM_PI_2_F, 0.4f } };
  vkm_vec3 euler;
  matrix.m03 = matrix.m13 = matrix.m23 = 1.0f;
  vkm_euler_to_mat4(&gimbal_lock, &matrix);
  munit_assert_float(matrix.m03, ==, 0.0f);
  munit_assert_float(matrix.m13, ==, 0.0f);
  munit_assert_float(matrix.m23, ==, 0.0f);
  matrix.m20 = 1.0f + FLT_EPSILON;
  vkm_mat4_to_euler(&matrix, &euler);
  munit_assert_float(euler.y, ==, CVKM_PI_2_F);
  return MUNIT_OK;
}

static MunitResult camera_transforms(const MunitParameter* params, void* userdata) {
  (void)params;
  (void)userdata;
  const vkm_vec3 eye = { { 3.0f, 4.0f, 5.0f } };
  const vkm_vec3 target = { { 6.0f, 8.0f, 5.0f } };
  const vkm_vec3 up = { { 0.0f, 1.0f, 1.0f } };
  const vkm_mat4 points = {
    .m00 = eye.x,    .m01 = eye.y,    .m02 = eye.z,    .m03 = 1.0f,
    .m10 = target.x, .m11 = target.y, .m12 = target.z, .m13 = 1.0f,
  };
  const vkm_mat4 identity = CVKM_MAT4_IDENTITY;
  const struct {
    void (*look_at)(const vkm_vec3*, const vkm_vec3*, const vkm_vec3*, vkm_mat4*);
    void (*look_rotation)(const vkm_vec3*, const vkm_vec3*, vkm_quat*);
    float target_depth;
  } conventions[] = {
    { vkm_look_at_lh, vkm_look_rotation_lh, 5.0f },
    { vkm_look_at_rh, vkm_look_rotation_rh, -5.0f },
  };
  vkm_vec3 direction;
  vkm_sub(&target, &eye, &direction);
  vkm_normalize(&direction, &direction);

  for (size_t i = 0; i < sizeof(conventions) / sizeof(conventions[0]); ++i) {
    vkm_mat4 view;
    conventions[i].look_at(&eye, &target, &up, &view);
    const vkm_mat4 projected = reference_mat4_product(&view, &points);
    munit_assert_float(fabsf(projected.m00), <=, 1e-5f);
    munit_assert_float(fabsf(projected.m01), <=, 1e-5f);
    munit_assert_float(fabsf(projected.m02), <=, 1e-5f);
    munit_assert_float(fabsf(projected.m10), <=, 1e-5f);
    munit_assert_float(fabsf(projected.m11), <=, 1e-5f);
    munit_assert_float(fabsf(projected.m12 - conventions[i].target_depth), <=, 1e-5f);

    vkm_quat orientation;
    vkm_mat4 rotation;
    conventions[i].look_rotation(&direction, &up, &orientation);
    vkm_quat_to_mat4(&orientation, &rotation);
    vkm_mat4 unrotated_view = reference_mat4_product(&view, &rotation);
    unrotated_view.m30 = unrotated_view.m31 = unrotated_view.m32 = 0.0f;
    assert_mat4_close(&unrotated_view, &identity);
  }
  return MUNIT_OK;
}

static MunitResult magnitude_edges(const MunitParameter* params, void* userdata) {
  (void)params;
  (void)userdata;
  const vkm_vec2 zero = CVKM_VEC2_ZERO;
  vkm_vec2 result = CVKM_VEC2_ONE;
  vkm_normalize(&zero, &result);
  munit_assert_true(vkm_eq(&zero, &result));

  const vkm_vec2 short_vector = { { 3.0f, 4.0f } };
  munit_assert_float(vkm_length(&short_vector), ==, 5.0f);
  const vkm_dvec4 ones = CVKM_DVEC4_ONE;
  munit_assert_double(vkm_magnitude(&ones), ==, 2.0);

  const vkm_bvec2 small_int = { { 30, 40 } };
  munit_assert_int8(vkm_magnitude(&small_int), ==, 50);
  const vkm_bvec2 large_int = { { INT8_MIN, INT8_MIN } };
  munit_assert_int8(vkm_magnitude(&large_int), ==, INT8_MAX);
  const vkm_uvec2 wide_int = { { UINT32_MAX, 0 } };
  munit_assert_uint32(vkm_magnitude(&wide_int), ==, UINT32_MAX);

  const vkm_usvec3 max_us = { { UINT16_MAX, UINT16_MAX, UINT16_MAX } };
  vkm_usvec3 product = CVKM_USVEC3_ONE;
  vkm_muladd(&max_us, &max_us, &product);
  munit_assert_uint16(product.z, ==, 2);
  munit_assert_uint16(vkm_dot(&max_us, &max_us), ==, 3);
  return MUNIT_OK;
}

static MunitResult scalar_edges(const MunitParameter* params, void* userdata) {
  (void)params;
  (void)userdata;
  munit_assert_int8(vkm_abs((int8_t)-9), ==, 9);
  munit_assert_int16(vkm_abs((int16_t)9), ==, 9);
  munit_assert_int32(vkm_abs((int32_t)0), ==, 0);
  munit_assert_int8(vkm_abs((int8_t)INT8_MIN), ==, INT8_MAX);
  munit_assert_int16(vkm_abs((int16_t)INT16_MIN), ==, INT16_MAX);
  munit_assert_int32(vkm_abs((int32_t)INT32_MIN), ==, INT32_MAX);
  munit_assert_int64(vkm_abs((int64_t)INT64_MIN), ==, INT64_MAX);
  munit_assert_uint32(vkm_lerp((uint32_t)100, (uint32_t)20, 0.25), ==, 80);
  munit_assert_uint8(vkm_lerp((uint8_t)10, (uint8_t)2, -0.5), ==, 14);
  munit_assert_int64(vkm_lerp((int64_t)INT64_MIN, (int64_t)INT64_MAX, 0.5), ==, -1);
  munit_assert_uint64(vkm_lerp((uint64_t)0, (uint64_t)UINT64_MAX, 1.0), ==, UINT64_MAX);
  munit_assert_uint64(vkm_lerp(UINT64_C(1) << 60, (uint64_t)0, 0.25), ==, UINT64_C(3) << 58);
  munit_assert_double(vkm_lerp(10.0, -2.0, 0.25), ==, 7.0);
  munit_assert_float(vkm_lerp(2.0f, 4.0f, 1.5f), ==, 5.0f);

  vkm_uvec3 a = { { 100, 2, 8 } };
  const vkm_uvec3 b = { { 20, 10, 5 } };
  vkm_lerp(&a, &b, 0.5, &a);
  const vkm_uvec3 expected = { { 60, 6, 7 } };
  munit_assert_true(vkm_eq(&a, &expected));
  vkm_min(&expected, &b, &a);
  munit_assert_uint32(vkm_scalar_min(&a), ==, 5);
  vkm_max(&expected, &b, &a);
  munit_assert_uint32(vkm_scalar_max(&a), ==, 60);
  return MUNIT_OK;
}

static void Simulate(ecs_iter_t* it) {
  vkm_position2d* positions = ecs_field(it, vkm_position2d, 0);
  vkm_velocity2d* velocities = ecs_field(it, vkm_velocity2d, 1);
  const vkm_damping* dampings = ecs_field(it, vkm_damping, 3);

  for (int i = 0; i < it->count; i++) {
    vkm_position2d* position = positions + i;
    vkm_velocity2d* velocity = velocities + i;
    const vkm_damping* damping = dampings ? dampings + i : NULL;

    vkm_vec2 delta;
    vkm_mul(velocity, it->delta_time, &delta);
    vkm_add(position, &delta, position);

    // Can't do it this way due to a false warning thrown by MSVC...
    //vkm_add(velocity, (&(vkm_vec2){ { 0.0f, -9.81f * it->delta_time } }), velocity);
    const vkm_vec2 operand = { { 0.0f, -9.81f * it->delta_time } };
    vkm_add(velocity, &operand, velocity);

    if (damping) {
      vkm_mul(velocity, *damping, velocity);
    }
  }
}

static MunitResult transform_math(const MunitParameter* params, void* userdata) {
  (void)params;
  (void)userdata;
  const vkm_mat3 matrix = { .raw = { 1, 0, 5, 2, 1, 6, 3, 4, 0 } };
  vkm_mat3 inverse = matrix;
  vkm_invert(&inverse, &inverse);
  vkm_mul(&matrix, &inverse, &inverse);
  for (int index = 0; index < 9; ++index) {
    munit_assert_float(fabsf(inverse.raw[index] - CVKM_MAT3_IDENTITY.raw[index]), <, 1e-5f);
  }
  vkm_transform2d parent = CVKM_TRANSFORM2D_IDENTITY;
  vkm_transform2d child = CVKM_TRANSFORM2D_IDENTITY;
  parent.position.x = 10;
  parent.rotation = CVKM_PI_2_F;
  child.position.x = 2;
  vkm_transform2d_compose(&parent, &child, &inverse);
  vkm_vec2 point = CVKM_VEC2_ZERO;
  vkm_mat3_transform_point(&inverse, &point, &point);
  munit_assert_float(fabsf(point.x - 10), <, 1e-5f);
  munit_assert_float(fabsf(point.y - 2), <, 1e-5f);
  vkm_transform3d transform = CVKM_TRANSFORM3D_IDENTITY;
  transform.rotation.z = transform.rotation.w = 2;
  transform.position.x = 3;
  vkm_mat4 world, view;
  vkm_transform3d_to_mat4(&transform, &world);
  vkm_mat4_view(&transform.position, &transform.rotation, &view);
  vkm_vec3 vector = { { 1, 0, 0 } };
  vkm_quat_rotate_vec3(&transform.rotation, &vector, &vector);
  munit_assert_float(vector.y, ==, 1);
  vkm_mat4_transform_point(&world, &vector, &vector);
  munit_assert_float(vector.x, ==, 2);
  munit_assert_true(vkm_mat4_project_point(&view, &vector, &vector));
  munit_assert_float(vector.y, ==, 1);
  return MUNIT_OK;
}

static MunitResult flecs(const MunitParameter* params, void* userdata) {
  (void)params;
  ecs_world_t* world = userdata;

  munit_assert_true(ecs_lookup(world, "cvkm.Vec3") == ecs_id(vkm_vec3));
  munit_assert_true(ecs_lookup(world, "cvkm.Position3D") == ecs_id(vkm_position3d));
  munit_assert_true(ecs_id(vkm_position3d) != ecs_id(vkm_vec3));
  munit_assert_string_equal(ecs_get_symbol(world, ecs_id(vkm_position3d)), "vkm_position3d");
  munit_assert_true(ecs_lookup(world, "cvkm.Scale") == ecs_id(vkm_uniform_scale));
  munit_assert_true(ecs_lookup(world, "cvkm.Transform2D") == ecs_id(vkm_transform2d));
  munit_assert_true(ecs_lookup(world, "cvkm.Transform3D") == ecs_id(vkm_transform3d));
  munit_assert_true(ecs_lookup(world, "cvkm.Transform3D.rotation") != 0);
  const ecs_entity_t entity = ecs_new(world);
  ecs_add(world, entity, vkm_transform2d);
  ecs_add(world, entity, vkm_transform3d);
  munit_assert_float(ecs_get(world, entity, vkm_transform2d)->scale.y, ==, 1);
  munit_assert_float(ecs_get(world, entity, vkm_transform3d)->rotation.w, ==, 1);
  munit_assert_float(ecs_get(world, entity, vkm_transform3d)->scale.z, ==, 1);

  const ecs_entity_t damped = ecs_new(world);
  const ecs_entity_t undamped = ecs_new(world);
  const ecs_entity_t entities[] = { damped, undamped };
  for (int i = 0; i < 2; ++i) {
    ecs_add(world, entities[i], vkm_position2d);
    ecs_set(world, entities[i], vkm_velocity2d, { .x = 4.0f, .y = 2.0f });
    ecs_add(world, entities[i], vkm_mass);
    munit_assert_float(*ecs_get(world, entities[i], vkm_mass), ==, 1.0f);
  }
  ecs_add(world, damped, vkm_damping);
  munit_assert_float(*ecs_get(world, damped, vkm_damping), ==, 0.999f);

  munit_assert_true(ecs_progress(world, 0.5f));
  const float expected_y = 2.0f - 9.81f * 0.5f;
  for (int i = 0; i < 2; ++i) {
    const vkm_position2d* position = ecs_get(world, entities[i], vkm_position2d);
    const vkm_velocity2d* velocity = ecs_get(world, entities[i], vkm_velocity2d);
    const float damping = entities[i] == damped ? 0.999f : 1.0f;
    munit_assert_float(position->x, ==, 2.0f);
    munit_assert_float(position->y, ==, 1.0f);
    munit_assert_float(velocity->x, ==, 4.0f * damping);
    munit_assert_float(velocity->y, ==, expected_y * damping);
  }

  return MUNIT_OK;
}

static void* flecs_setup(const MunitParameter params[], void* user_data) {
  (void)params;
  (void)user_data;

  ecs_world_t* world = ecs_init();

  ECS_IMPORT(world, cvkm);

  ECS_SYSTEM(world, Simulate, EcsOnUpdate,
    [inout] cvkm.Position2D,
    [inout] cvkm.Velocity2D,
    [in] cvkm.Mass,
    [in] ?cvkm.Damping
  );
  
  return world;
}

static void flecs_tear_down(void* fixture) {
  ecs_fini(fixture);
}

#define DEFINE_TEST(test_name, func) {\
  .name = test_name,\
  .test = func,\
}

int main(const int argc, char* const* argv) {
#define CVKM_VEC_COMMON_TESTS(type) \
  DEFINE_TEST("/add", type##_add),\
  DEFINE_TEST("/sub", type##_sub),\
  DEFINE_TEST("/mul", type##_mul),\
  DEFINE_TEST("/div", type##_div),\
  DEFINE_TEST("/mul_scalar", type##_mul_scalar),\
  DEFINE_TEST("/div_scalar", type##_div_scalar),\
  DEFINE_TEST("/dot", type##_dot),\
  DEFINE_TEST("/cross", type##_cross),\
  DEFINE_TEST("/sqr_magnitude", type##_sqr_magnitude),\
  DEFINE_TEST("/magnitude", type##_magnitude),\
  DEFINE_TEST("/clear", type##_clear),\
  DEFINE_TEST("/eq", type##_eq),\
  DEFINE_TEST("/lt", type##_lt),\
  DEFINE_TEST("/gt", type##_gt),\
  DEFINE_TEST("/le", type##_le),\
  DEFINE_TEST("/ge", type##_ge)

#define CVKM_VEC_TEST_SUITE_DECL_FOR_UNSIGNED_INTS(type) MunitTest type##_tests[] = {\
  CVKM_VEC_COMMON_TESTS(type),\
  { 0 },\
}

#define CVKM_VEC_TEST_SUITE_DECL_FOR_INTS(type) MunitTest type##_tests[] = {\
  CVKM_VEC_COMMON_TESTS(type),\
  DEFINE_TEST("/invert", type##_invert),\
  { 0 },\
}

#define CVKM_VEC_TEST_SUITE_DECL(type) MunitTest type##_tests[] = {\
  CVKM_VEC_COMMON_TESTS(type),\
  DEFINE_TEST("/invert", type##_invert),\
  DEFINE_TEST("/normalize", type##_normalize),\
  { 0 },\
}

  CVKM_VEC_TEST_SUITE_DECL_FOR_INTS(bvec3);
  CVKM_VEC_TEST_SUITE_DECL_FOR_UNSIGNED_INTS(ubvec3);
  CVKM_VEC_TEST_SUITE_DECL_FOR_INTS(svec3);
  CVKM_VEC_TEST_SUITE_DECL_FOR_UNSIGNED_INTS(usvec3);
  CVKM_VEC_TEST_SUITE_DECL_FOR_INTS(ivec3);
  CVKM_VEC_TEST_SUITE_DECL_FOR_UNSIGNED_INTS(uvec3);
  CVKM_VEC_TEST_SUITE_DECL_FOR_INTS(lvec3);
  CVKM_VEC_TEST_SUITE_DECL_FOR_UNSIGNED_INTS(ulvec3);
  CVKM_VEC_TEST_SUITE_DECL(vec3);
  CVKM_VEC_TEST_SUITE_DECL(dvec3);

  MunitTest mat4_tests[] = {
    DEFINE_TEST("/translate", translate),
    DEFINE_TEST("/products", matrix_products),
    DEFINE_TEST("/transforms", transform_math),
    DEFINE_TEST("/inverse", matrix_inverse),
    DEFINE_TEST("/rotation-conversions", rotation_conversions),
    DEFINE_TEST("/camera-transforms", camera_transforms),
    { 0 },
  };

  MunitTest edge_tests[] = {
    DEFINE_TEST("/scalar", scalar_edges),
    DEFINE_TEST("/magnitude", magnitude_edges),
    { 0 },
  };

  MunitTest flecs_tests[] = {
    {
      .name = "/basic-system",
      .test = flecs,
      .setup = flecs_setup,
      .tear_down = flecs_tear_down,
      .options = MUNIT_TEST_OPTION_SINGLE_ITERATION,
    },
    { 0 },
  };

#define CVKM_VEC_TEST_SUITE(type) {\
  .prefix = "/"#type,\
  .tests = type##_tests,\
}

  MunitSuite suites[] = {
    CVKM_VEC_TEST_SUITE(bvec3),
    CVKM_VEC_TEST_SUITE(ubvec3),
    CVKM_VEC_TEST_SUITE(svec3),
    CVKM_VEC_TEST_SUITE(usvec3),
    CVKM_VEC_TEST_SUITE(ivec3),
    CVKM_VEC_TEST_SUITE(uvec3),
    CVKM_VEC_TEST_SUITE(lvec3),
    CVKM_VEC_TEST_SUITE(ulvec3),
    CVKM_VEC_TEST_SUITE(vec3),
    CVKM_VEC_TEST_SUITE(dvec3),
    CVKM_VEC_TEST_SUITE(mat4),
    CVKM_VEC_TEST_SUITE(edge),
    CVKM_VEC_TEST_SUITE(flecs),
    { 0 },
  };

  const MunitSuite main_suite = {
    .prefix = "/cvkm",
    .suites = suites,
    .iterations = 128,
  };

  return munit_suite_main(&main_suite, NULL, argc, argv);
}
