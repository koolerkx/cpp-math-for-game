#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>

#include "Math.h"


//=============================================================================
// Compile-time Tests (static_assert)
//=============================================================================

// Test constexpr constants
static_assert(Math::Pi > 3.14f && Math::Pi < 3.15f, "Pi should be approximately 3.14159");
static_assert(Math::TwoPi > 6.28f && Math::TwoPi < 6.29f, "TwoPi should be approximately 6.283");
static_assert(Math::PiOver2 > 1.57f && Math::PiOver2 < 1.58f, "PiOver2 should be approximately 1.5708");
static_assert(Math::PiOver4 > 0.78f && Math::PiOver4 < 0.79f, "PiOver4 should be approximately 0.785");

// Test constexpr conversion functions
static_assert(Math::ToRadians(180.0f) > 3.14f && Math::ToRadians(180.0f) < 3.15f, "180 degrees should be Pi radians");
static_assert(Math::ToRadians(90.0f) > 1.57f && Math::ToRadians(90.0f) < 1.58f, "90 degrees should be Pi/2 radians");
static_assert(Math::ToDegrees(Math::Pi) > 179.9f && Math::ToDegrees(Math::Pi) < 180.1f, "Pi radians should be 180 degrees");
static_assert(Math::ToRadians(0.0f) == 0.0f, "0 degrees should be 0 radians");
static_assert(Math::ToDegrees(0.0f) == 0.0f, "0 radians should be 0 degrees");

//=============================================================================
// Helper for floating point comparison in tests
//=============================================================================

bool ApproxEqual(float a, float b, float epsilon = 0.0001f) {
  return std::abs(a - b) < epsilon;
}

bool ApproxEqual(const Math::Vector2& a, const Math::Vector2& b, float epsilon = 0.0001f) {
  return ApproxEqual(a.x, b.x, epsilon) && ApproxEqual(a.y, b.y, epsilon);
}

bool ApproxEqual(const Math::Vector3& a, const Math::Vector3& b, float epsilon = 0.0001f) {
  return ApproxEqual(a.x, b.x, epsilon) && ApproxEqual(a.y, b.y, epsilon) && ApproxEqual(a.z, b.z, epsilon);
}

bool ApproxEqual(const Math::Vector4& a, const Math::Vector4& b, float epsilon = 0.0001f) {
  return ApproxEqual(a.x, b.x, epsilon) && ApproxEqual(a.y, b.y, epsilon) && ApproxEqual(a.z, b.z, epsilon) &&
         ApproxEqual(a.w, b.w, epsilon);
}

bool ApproxEqual(const Math::Quaternion& a, const Math::Quaternion& b, float epsilon = 0.0001f) {
  // Quaternions q and -q represent the same rotation
  bool same =
    ApproxEqual(a.x, b.x, epsilon) && ApproxEqual(a.y, b.y, epsilon) && ApproxEqual(a.z, b.z, epsilon) && ApproxEqual(a.w, b.w, epsilon);
  bool negSame = ApproxEqual(a.x, -b.x, epsilon) && ApproxEqual(a.y, -b.y, epsilon) && ApproxEqual(a.z, -b.z, epsilon) &&
                 ApproxEqual(a.w, -b.w, epsilon);
  return same || negSame;
}

//=============================================================================
// Runtime Tests
//=============================================================================

void TestUtilityFunctions() {
  std::cout << "Testing utility functions..." << std::endl;

  // NearZero
  assert(Math::NearZero(0.0f));
  assert(Math::NearZero(0.0001f));
  assert(!Math::NearZero(1.0f));
  assert(Math::NearZero(0.01f, 0.1f));

  // NearEqual
  assert(Math::NearEqual(1.0f, 1.0001f));
  assert(!Math::NearEqual(1.0f, 2.0f));
  assert(Math::NearEqual(1.0f, 1.05f, 0.1f));

  // Clamp
  assert(Math::Clamp(5.0f, 0.0f, 10.0f) == 5.0f);
  assert(Math::Clamp(-5.0f, 0.0f, 10.0f) == 0.0f);
  assert(Math::Clamp(15.0f, 0.0f, 10.0f) == 10.0f);

  // Lerp
  assert(ApproxEqual(Math::Lerp(0.0f, 10.0f, 0.0f), 0.0f));
  assert(ApproxEqual(Math::Lerp(0.0f, 10.0f, 1.0f), 10.0f));
  assert(ApproxEqual(Math::Lerp(0.0f, 10.0f, 0.5f), 5.0f));

  // Min/Max/Abs
  assert(Math::Min(3.0f, 5.0f) == 3.0f);
  assert(Math::Max(3.0f, 5.0f) == 5.0f);
  assert(Math::Abs(-5.0f) == 5.0f);
  assert(Math::Abs(5.0f) == 5.0f);

  // Trig functions
  assert(ApproxEqual(Math::Sin(0.0f), 0.0f));
  assert(ApproxEqual(Math::Cos(0.0f), 1.0f));
  assert(ApproxEqual(Math::Sin(Math::PiOver2), 1.0f));
  assert(ApproxEqual(Math::Sqrt(4.0f), 2.0f));
  assert(ApproxEqual(Math::Sqrt(9.0f), 3.0f));

  std::cout << "  Utility functions: PASSED" << std::endl;
}

void TestVector2() {
  std::cout << "Testing Vector2..." << std::endl;

  // Constructors and static constants
  Math::Vector2 zero = Math::Vector2::Zero;
  assert(zero.x == 0.0f && zero.y == 0.0f);

  Math::Vector2 one = Math::Vector2::One;
  assert(one.x == 1.0f && one.y == 1.0f);

  Math::Vector2 v1(3.0f, 4.0f);
  assert(v1.x == 3.0f && v1.y == 4.0f);

  // Arithmetic operators
  Math::Vector2 v2(1.0f, 2.0f);
  Math::Vector2 sum = v1 + v2;
  assert(ApproxEqual(sum, Math::Vector2(4.0f, 6.0f)));

  Math::Vector2 diff = v1 - v2;
  assert(ApproxEqual(diff, Math::Vector2(2.0f, 2.0f)));

  Math::Vector2 scaled = v1 * 2.0f;
  assert(ApproxEqual(scaled, Math::Vector2(6.0f, 8.0f)));

  Math::Vector2 divided = v1 / 2.0f;
  assert(ApproxEqual(divided, Math::Vector2(1.5f, 2.0f)));

  // Negation
  Math::Vector2 neg = -v1;
  assert(ApproxEqual(neg, Math::Vector2(-3.0f, -4.0f)));

  // Length
  assert(ApproxEqual(v1.Length(), 5.0f));
  assert(ApproxEqual(v1.LengthSquared(), 25.0f));

  // Dot product
  assert(ApproxEqual(v1.Dot(v2), 11.0f));  // 3*1 + 4*2 = 11

  // Cross product (2D returns scalar)
  Math::Vector2 a(1.0f, 0.0f);
  Math::Vector2 b(0.0f, 1.0f);
  assert(ApproxEqual(a.Cross(b), 1.0f));

  // Normalize
  Math::Vector2 toNorm(3.0f, 4.0f);
  Math::Vector2 normalized = toNorm.Normalized();
  assert(ApproxEqual(normalized.Length(), 1.0f));
  assert(ApproxEqual(normalized, Math::Vector2(0.6f, 0.8f)));

  // Perpendicular
  Math::Vector2 perp = Math::Vector2::UnitX.Perp();
  assert(ApproxEqual(perp, Math::Vector2(0.0f, 1.0f)));

  // Static utilities
  assert(ApproxEqual(Math::Vector2::Distance(zero, v1), 5.0f));
  assert(ApproxEqual(Math::Vector2::DistanceSquared(zero, v1), 25.0f));

  Math::Vector2 lerped = Math::Vector2::Lerp(zero, one, 0.5f);
  assert(ApproxEqual(lerped, Math::Vector2(0.5f, 0.5f)));

  // Element access
  assert(v1[0] == 3.0f);
  assert(v1[1] == 4.0f);

  std::cout << "  Vector2: PASSED" << std::endl;
}

void TestVector3() {
  std::cout << "Testing Vector3..." << std::endl;

  // Constructors and static constants
  assert(ApproxEqual(Math::Vector3::Zero, Math::Vector3(0.0f, 0.0f, 0.0f)));
  assert(ApproxEqual(Math::Vector3::One, Math::Vector3(1.0f, 1.0f, 1.0f)));
  assert(ApproxEqual(Math::Vector3::UnitX, Math::Vector3(1.0f, 0.0f, 0.0f)));
  assert(ApproxEqual(Math::Vector3::UnitY, Math::Vector3(0.0f, 1.0f, 0.0f)));
  assert(ApproxEqual(Math::Vector3::UnitZ, Math::Vector3(0.0f, 0.0f, 1.0f)));

  Math::Vector3 v1(1.0f, 2.0f, 3.0f);
  Math::Vector3 v2(4.0f, 5.0f, 6.0f);

  // Arithmetic
  assert(ApproxEqual(v1 + v2, Math::Vector3(5.0f, 7.0f, 9.0f)));
  assert(ApproxEqual(v1 - v2, Math::Vector3(-3.0f, -3.0f, -3.0f)));
  assert(ApproxEqual(v1 * 2.0f, Math::Vector3(2.0f, 4.0f, 6.0f)));
  assert(ApproxEqual(2.0f * v1, Math::Vector3(2.0f, 4.0f, 6.0f)));
  assert(ApproxEqual(v1 / 2.0f, Math::Vector3(0.5f, 1.0f, 1.5f)));
  assert(ApproxEqual(-v1, Math::Vector3(-1.0f, -2.0f, -3.0f)));

  // Length
  Math::Vector3 v345(3.0f, 4.0f, 0.0f);
  assert(ApproxEqual(v345.Length(), 5.0f));
  assert(ApproxEqual(v345.LengthSquared(), 25.0f));

  // Dot product
  assert(ApproxEqual(v1.Dot(v2), 32.0f));  // 1*4 + 2*5 + 3*6 = 32

  // Cross product
  Math::Vector3 crossResult = Math::Vector3::UnitX.Cross(Math::Vector3::UnitY);
  assert(ApproxEqual(crossResult, Math::Vector3::UnitZ));

  crossResult = Math::Vector3::UnitY.Cross(Math::Vector3::UnitZ);
  assert(ApproxEqual(crossResult, Math::Vector3::UnitX));

  // Normalize
  Math::Vector3 normalized = v345.Normalized();
  assert(ApproxEqual(normalized.Length(), 1.0f));

  // ProjectOnto
  Math::Vector3 proj = Math::Vector3(3.0f, 4.0f, 0.0f).ProjectOnto(Math::Vector3::UnitX);
  assert(ApproxEqual(proj, Math::Vector3(3.0f, 0.0f, 0.0f)));

  // Reflect
  Math::Vector3 incident(1.0f, -1.0f, 0.0f);
  Math::Vector3 normal(0.0f, 1.0f, 0.0f);
  Math::Vector3 reflected = incident.Reflect(normal);
  assert(ApproxEqual(reflected, Math::Vector3(1.0f, 1.0f, 0.0f)));

  // Distance
  assert(ApproxEqual(Math::Vector3::Distance(Math::Vector3::Zero, v345), 5.0f));

  // Angle
  float angle = Math::Vector3::Angle(Math::Vector3::UnitX, Math::Vector3::UnitY);
  assert(ApproxEqual(angle, Math::PiOver2));

  // Lerp
  Math::Vector3 lerped = Math::Vector3::Lerp(Math::Vector3::Zero, Math::Vector3::One, 0.5f);
  assert(ApproxEqual(lerped, Math::Vector3(0.5f, 0.5f, 0.5f)));

  // Min/Max
  Math::Vector3 minVec = Math::Vector3::Min(v1, v2);
  assert(ApproxEqual(minVec, v1));

  Math::Vector3 maxVec = Math::Vector3::Max(v1, v2);
  assert(ApproxEqual(maxVec, v2));

  // Orthonormal basis
  Math::Vector3 tangent, bitangent;
  Math::Vector3::CreateOrthonormalBasis(Math::Vector3::UnitZ, tangent, bitangent);
  assert(ApproxEqual(tangent.Length(), 1.0f));
  assert(ApproxEqual(bitangent.Length(), 1.0f));
  assert(ApproxEqual(tangent.Dot(Math::Vector3::UnitZ), 0.0f));
  assert(ApproxEqual(bitangent.Dot(Math::Vector3::UnitZ), 0.0f));

  std::cout << "  Vector3: PASSED" << std::endl;
}

void TestVector4() {
  std::cout << "Testing Vector4..." << std::endl;

  // Constructors
  Math::Vector4 v1(1.0f, 2.0f, 3.0f, 4.0f);
  assert(v1.x == 1.0f && v1.y == 2.0f && v1.z == 3.0f && v1.w == 4.0f);

  // From Vector3
  Math::Vector4 v2(Math::Vector3(1.0f, 2.0f, 3.0f), 1.0f);
  assert(ApproxEqual(v2, Math::Vector4(1.0f, 2.0f, 3.0f, 1.0f)));

  // Static constants
  assert(ApproxEqual(Math::Vector4::Zero, Math::Vector4(0.0f, 0.0f, 0.0f, 0.0f)));
  assert(ApproxEqual(Math::Vector4::One, Math::Vector4(1.0f, 1.0f, 1.0f, 1.0f)));

  // Arithmetic
  Math::Vector4 v3(1.0f, 1.0f, 1.0f, 1.0f);
  assert(ApproxEqual(v1 + v3, Math::Vector4(2.0f, 3.0f, 4.0f, 5.0f)));
  assert(ApproxEqual(v1 - v3, Math::Vector4(0.0f, 1.0f, 2.0f, 3.0f)));
  assert(ApproxEqual(v1 * 2.0f, Math::Vector4(2.0f, 4.0f, 6.0f, 8.0f)));
  assert(ApproxEqual(-v1, Math::Vector4(-1.0f, -2.0f, -3.0f, -4.0f)));

  // Length (4D)
  Math::Vector4 v4(1.0f, 0.0f, 0.0f, 0.0f);
  assert(ApproxEqual(v4.Length(), 1.0f));
  assert(ApproxEqual(v4.LengthSquared(), 1.0f));

  // Dot
  assert(ApproxEqual(v1.Dot(v3), 10.0f));  // 1+2+3+4

  // Normalize
  Math::Vector4 normalized = Math::Vector4(2.0f, 0.0f, 0.0f, 0.0f).Normalized();
  assert(ApproxEqual(normalized.Length(), 1.0f));

  // ToVector3
  Math::Vector3 v3FromV4 = v1.ToVector3();
  assert(ApproxEqual(v3FromV4, Math::Vector3(1.0f, 2.0f, 3.0f)));

  std::cout << "  Vector4: PASSED" << std::endl;
}

void TestMatrix3() {
  std::cout << "Testing Matrix3..." << std::endl;

  // Identity
  Math::Matrix3 identity = Math::Matrix3::Identity;
  assert(ApproxEqual(identity(0, 0), 1.0f));
  assert(ApproxEqual(identity(1, 1), 1.0f));
  assert(ApproxEqual(identity(2, 2), 1.0f));
  assert(ApproxEqual(identity(0, 1), 0.0f));

  // Scale
  Math::Matrix3 scale = Math::Matrix3::CreateScale(2.0f);
  Math::Vector3 v(1.0f, 1.0f, 1.0f);
  Math::Vector3 scaled = scale * v;
  assert(ApproxEqual(scaled, Math::Vector3(2.0f, 2.0f, 2.0f)));

  // Non-uniform scale
  Math::Matrix3 nonUniformScale = Math::Matrix3::CreateScale(2.0f, 3.0f, 4.0f);
  Math::Vector3 scaledNU = nonUniformScale * v;
  assert(ApproxEqual(scaledNU, Math::Vector3(2.0f, 3.0f, 4.0f)));

  // Rotation Z (2D rotation)
  Math::Matrix3 rotZ = Math::Matrix3::CreateRotationZ(Math::PiOver2);
  Math::Vector3 rotated = rotZ * Math::Vector3::UnitX;
  assert(ApproxEqual(rotated, Math::Vector3(0.0f, 1.0f, 0.0f)));

  // Transpose
  Math::Matrix3 m;
  m(0, 1) = 5.0f;
  Math::Matrix3 transposed = m.Transposed();
  assert(ApproxEqual(transposed(1, 0), 5.0f));
  assert(ApproxEqual(transposed(0, 1), 0.0f));

  // Determinant of identity
  assert(ApproxEqual(identity.Determinant(), 1.0f));

  // Matrix multiplication
  Math::Matrix3 scale2 = Math::Matrix3::CreateScale(2.0f);
  Math::Matrix3 scale4 = scale2 * scale2;
  Math::Vector3 result = scale4 * Math::Vector3(1.0f, 1.0f, 1.0f);
  assert(ApproxEqual(result, Math::Vector3(4.0f, 4.0f, 4.0f)));

  std::cout << "  Matrix3: PASSED" << std::endl;
}

void TestMatrix4() {
  std::cout << "Testing Matrix4..." << std::endl;

  // Identity
  Math::Matrix4 identity = Math::Matrix4::Identity;
  assert(ApproxEqual(identity(0, 0), 1.0f));
  assert(ApproxEqual(identity(3, 3), 1.0f));

  // Translation
  Math::Matrix4 translation = Math::Matrix4::CreateTranslation(Math::Vector3(1.0f, 2.0f, 3.0f));
  Math::Vector3 point = translation.TransformPoint(Math::Vector3::Zero);
  assert(ApproxEqual(point, Math::Vector3(1.0f, 2.0f, 3.0f)));

  // TransformVector should NOT apply translation
  Math::Vector3 vector = translation.TransformVector(Math::Vector3(1.0f, 0.0f, 0.0f));
  assert(ApproxEqual(vector, Math::Vector3(1.0f, 0.0f, 0.0f)));

  // Scale
  Math::Matrix4 scale = Math::Matrix4::CreateScale(2.0f);
  Math::Vector3 scaled = scale.TransformPoint(Math::Vector3(1.0f, 1.0f, 1.0f));
  assert(ApproxEqual(scaled, Math::Vector3(2.0f, 2.0f, 2.0f)));

  // Rotation X
  Math::Matrix4 rotX = Math::Matrix4::CreateRotationX(Math::PiOver2);
  Math::Vector3 rotatedX = rotX.TransformPoint(Math::Vector3::UnitY);
  assert(ApproxEqual(rotatedX, Math::Vector3(0.0f, 0.0f, 1.0f)));

  // Rotation Y
  Math::Matrix4 rotY = Math::Matrix4::CreateRotationY(Math::PiOver2);
  Math::Vector3 rotatedY = rotY.TransformPoint(Math::Vector3::UnitZ);
  assert(ApproxEqual(rotatedY, Math::Vector3(1.0f, 0.0f, 0.0f)));

  // Rotation Z
  Math::Matrix4 rotZ = Math::Matrix4::CreateRotationZ(Math::PiOver2);
  Math::Vector3 rotatedZ = rotZ.TransformPoint(Math::Vector3::UnitX);
  assert(ApproxEqual(rotatedZ, Math::Vector3(0.0f, 1.0f, 0.0f)));

  // GetTranslation
  Math::Vector3 extractedTrans = translation.GetTranslation();
  assert(ApproxEqual(extractedTrans, Math::Vector3(1.0f, 2.0f, 3.0f)));

  // GetScale
  Math::Matrix4 scaleMatrix = Math::Matrix4::CreateScale(Math::Vector3(2.0f, 3.0f, 4.0f));
  Math::Vector3 extractedScale = scaleMatrix.GetScale();
  assert(ApproxEqual(extractedScale, Math::Vector3(2.0f, 3.0f, 4.0f)));

  // Transpose
  Math::Matrix4 transposed = identity.Transposed();
  assert(ApproxEqual(transposed(0, 0), 1.0f));

  // Determinant
  assert(ApproxEqual(identity.Determinant(), 1.0f));

  // Inverse
  Math::Matrix4 inverted = translation.Inverted();
  Math::Vector3 backToOrigin = inverted.TransformPoint(Math::Vector3(1.0f, 2.0f, 3.0f));
  assert(ApproxEqual(backToOrigin, Math::Vector3::Zero));

  // TRS composition
  Math::Matrix4 trs = Math::Matrix4::CreateFromTRS(Math::Vector3(10.0f, 0.0f, 0.0f), Math::Quaternion::Identity, Math::Vector3::One);
  Math::Vector3 trsPoint = trs.TransformPoint(Math::Vector3::Zero);
  assert(ApproxEqual(trsPoint, Math::Vector3(10.0f, 0.0f, 0.0f)));

  // Matrix multiplication (row-major, row-vector convention)
  // combined = scale * translation means: first scale, then translate
  Math::Matrix4 combined = scale * translation;
  Math::Vector3 combinedResult = combined.TransformPoint(Math::Vector3::Zero);
  // (0,0,0) scaled by 2 = (0,0,0), then translated by (1,2,3) = (1,2,3)
  assert(ApproxEqual(combinedResult, Math::Vector3(1.0f, 2.0f, 3.0f)));

  // Test non-zero point to verify order
  Math::Vector3 nonZeroResult = combined.TransformPoint(Math::Vector3(1.0f, 1.0f, 1.0f));
  // (1,1,1) scaled by 2 = (2,2,2), then translated by (1,2,3) = (3,4,5)
  assert(ApproxEqual(nonZeroResult, Math::Vector3(3.0f, 4.0f, 5.0f)));

  std::cout << "  Matrix4: PASSED" << std::endl;
}

void TestQuaternion() {
  std::cout << "Testing Quaternion..." << std::endl;

  // Identity
  Math::Quaternion identity = Math::Quaternion::Identity;
  assert(ApproxEqual(identity.x, 0.0f));
  assert(ApproxEqual(identity.y, 0.0f));
  assert(ApproxEqual(identity.z, 0.0f));
  assert(ApproxEqual(identity.w, 1.0f));

  // Length
  assert(ApproxEqual(identity.Length(), 1.0f));
  assert(ApproxEqual(identity.LengthSquared(), 1.0f));

  // Axis-angle creation
  Math::Quaternion rotZ90 = Math::Quaternion::CreateFromAxisAngle(Math::Vector3::UnitZ, Math::PiOver2);
  Math::Vector3 rotated = rotZ90.RotateVector(Math::Vector3::UnitX);
  assert(ApproxEqual(rotated, Math::Vector3(0.0f, 1.0f, 0.0f)));

  // Euler angles
  Math::Quaternion fromEuler = Math::Quaternion::CreateFromEulerAngles(0.0f, 0.0f, Math::PiOver2);
  Math::Vector3 eulerRotated = fromEuler.RotateVector(Math::Vector3::UnitX);
  assert(ApproxEqual(eulerRotated, Math::Vector3(0.0f, 1.0f, 0.0f)));

  // ToMatrix
  Math::Matrix4 mat = rotZ90.ToMatrix();
  Math::Vector3 matRotated = mat.TransformPoint(Math::Vector3::UnitX);
  assert(ApproxEqual(matRotated, Math::Vector3(0.0f, 1.0f, 0.0f)));

  // Quaternion multiplication (composing rotations)
  Math::Quaternion rotZ45_1 = Math::Quaternion::CreateFromAxisAngle(Math::Vector3::UnitZ, Math::PiOver4);
  Math::Quaternion rotZ45_2 = Math::Quaternion::CreateFromAxisAngle(Math::Vector3::UnitZ, Math::PiOver4);
  Math::Quaternion combined = rotZ45_1 * rotZ45_2;
  Math::Vector3 combinedRotated = combined.RotateVector(Math::Vector3::UnitX);
  assert(ApproxEqual(combinedRotated, Math::Vector3(0.0f, 1.0f, 0.0f)));

  // Conjugate and Inverse
  Math::Quaternion conj = rotZ90.Conjugate();
  Math::Vector3 conjRotated = conj.RotateVector(Math::Vector3::UnitY);
  assert(ApproxEqual(conjRotated, Math::Vector3(1.0f, 0.0f, 0.0f)));

  Math::Quaternion inv = rotZ90.Inverse();
  Math::Quaternion shouldBeIdentity = rotZ90 * inv;
  assert(ApproxEqual(shouldBeIdentity, Math::Quaternion::Identity));

  // Dot product
  assert(ApproxEqual(identity.Dot(identity), 1.0f));

  // Slerp
  Math::Quaternion slerpResult = Math::Quaternion::Slerp(identity, rotZ90, 0.5f);
  Math::Vector3 slerpRotated = slerpResult.RotateVector(Math::Vector3::UnitX);
  // Should be 45 degrees rotated
  assert(ApproxEqual(slerpRotated.x, 0.7071f, 0.01f));
  assert(ApproxEqual(slerpRotated.y, 0.7071f, 0.01f));

  // FromToRotation
  Math::Quaternion fromTo = Math::Quaternion::FromToRotation(Math::Vector3::UnitX, Math::Vector3::UnitY);
  Math::Vector3 fromToRotated = fromTo.RotateVector(Math::Vector3::UnitX);
  assert(ApproxEqual(fromToRotated, Math::Vector3::UnitY));

  // ToAxisAngle - verify the rotation result rather than exact axis/angle values
  // (different implementations may return equivalent but different axis/angle pairs)
  Math::Vector3 axis;
  float angle;
  rotZ90.ToAxisAngle(axis, angle);
  Math::Quaternion reconstructed = Math::Quaternion::CreateFromAxisAngle(axis, angle);
  Math::Vector3 reconstructedRotated = reconstructed.RotateVector(Math::Vector3::UnitX);
  assert(ApproxEqual(reconstructedRotated, Math::Vector3(0.0f, 1.0f, 0.0f)));

  std::cout << "  Quaternion: PASSED" << std::endl;
}

void TestCollisionPrimitives() {
  std::cout << "Testing collision primitives..." << std::endl;

  // Ray
  Math::Ray ray(Math::Vector3::Zero, Math::Vector3::UnitZ);
  assert(ApproxEqual(ray.PointAt(5.0f), Math::Vector3(0.0f, 0.0f, 5.0f)));

  // Plane
  Math::Plane plane(Math::Vector3::UnitY, 0.0f);
  assert(ApproxEqual(plane.SignedDistance(Math::Vector3(0.0f, 5.0f, 0.0f)), 5.0f));
  assert(ApproxEqual(plane.SignedDistance(Math::Vector3(0.0f, -3.0f, 0.0f)), -3.0f));

  // Plane from 3 points
  Math::Plane planeFromPoints(Math::Vector3(0.0f, 0.0f, 0.0f), Math::Vector3(1.0f, 0.0f, 0.0f), Math::Vector3(0.0f, 0.0f, 1.0f));
  assert(ApproxEqual(std::abs(planeFromPoints.normal.y), 1.0f, 0.01f));

  // Sphere
  Math::Sphere sphere(Math::Vector3::Zero, 5.0f);
  assert(sphere.Contains(Math::Vector3(1.0f, 1.0f, 1.0f)));
  assert(!sphere.Contains(Math::Vector3(10.0f, 0.0f, 0.0f)));

  Math::Sphere sphere2(Math::Vector3(3.0f, 0.0f, 0.0f), 3.0f);
  assert(sphere.Intersects(sphere2));

  Math::Sphere sphere3(Math::Vector3(100.0f, 0.0f, 0.0f), 1.0f);
  assert(!sphere.Intersects(sphere3));

  // AABB
  Math::AABB box(Math::Vector3(-1.0f, -1.0f, -1.0f), Math::Vector3(1.0f, 1.0f, 1.0f));
  assert(ApproxEqual(box.GetCenter(), Math::Vector3::Zero));
  assert(ApproxEqual(box.GetExtents(), Math::Vector3::One));

  assert(box.Contains(Math::Vector3::Zero));
  assert(!box.Contains(Math::Vector3(10.0f, 0.0f, 0.0f)));

  Math::AABB box2(Math::Vector3(0.0f, 0.0f, 0.0f), Math::Vector3(2.0f, 2.0f, 2.0f));
  assert(box.Intersects(box2));

  Math::AABB box3(Math::Vector3(10.0f, 10.0f, 10.0f), Math::Vector3(12.0f, 12.0f, 12.0f));
  assert(!box.Intersects(box3));

  // AABB-Sphere intersection
  Math::Sphere sphereNearBox(Math::Vector3(2.0f, 0.0f, 0.0f), 1.5f);
  assert(box.Intersects(sphereNearBox));

  // Encapsulate
  Math::AABB growingBox(Math::Vector3::Zero, Math::Vector3::Zero);
  growingBox.Encapsulate(Math::Vector3(5.0f, 5.0f, 5.0f));
  assert(ApproxEqual(growingBox.max, Math::Vector3(5.0f, 5.0f, 5.0f)));

  std::cout << "  Collision primitives: PASSED" << std::endl;
}

void TestIntersections() {
  std::cout << "Testing intersection tests..." << std::endl;

  // Ray-Plane
  Math::Ray ray(Math::Vector3(0.0f, 5.0f, 0.0f), Math::Vector3(0.0f, -1.0f, 0.0f));
  Math::Plane plane(Math::Vector3::UnitY, 0.0f);
  float distance = 0.0f;
  assert(Math::Intersects(ray, plane, distance));
  assert(ApproxEqual(distance, 5.0f));

  // Ray parallel to plane (no intersection)
  Math::Ray parallelRay(Math::Vector3(0.0f, 5.0f, 0.0f), Math::Vector3(1.0f, 0.0f, 0.0f));
  assert(!Math::Intersects(parallelRay, plane, distance));

  // Ray-Sphere
  Math::Ray sphereRay(Math::Vector3(0.0f, 0.0f, -10.0f), Math::Vector3::UnitZ);
  Math::Sphere sphere(Math::Vector3::Zero, 1.0f);
  assert(Math::Intersects(sphereRay, sphere, distance));
  assert(ApproxEqual(distance, 9.0f));

  // Ray missing sphere
  Math::Ray missRay(Math::Vector3(10.0f, 10.0f, -10.0f), Math::Vector3::UnitZ);
  assert(!Math::Intersects(missRay, sphere, distance));

  // Ray-AABB
  Math::Ray boxRay(Math::Vector3(0.0f, 0.0f, -10.0f), Math::Vector3::UnitZ);
  Math::AABB box(Math::Vector3(-1.0f, -1.0f, -1.0f), Math::Vector3(1.0f, 1.0f, 1.0f));
  assert(Math::Intersects(boxRay, box, distance));
  assert(ApproxEqual(distance, 9.0f));

  // Ray missing AABB
  Math::Ray missBoxRay(Math::Vector3(10.0f, 10.0f, -10.0f), Math::Vector3::UnitZ);
  assert(!Math::Intersects(missBoxRay, box, distance));

  std::cout << "  Intersection tests: PASSED" << std::endl;
}

void TestMatrixMemoryLayout() {
  std::cout << "Testing Matrix4 memory layout (row-major)..." << std::endl;

  // Row-major storage: translation should be in the 4th ROW (indices 12, 13, 14, 15)
  // Memory layout:
  //  [0]  [1]  [2]  [3]   <- row 0
  //  [4]  [5]  [6]  [7]   <- row 1
  //  [8]  [9]  [10] [11]  <- row 2
  //  [12] [13] [14] [15]  <- row 3 (translation here for row-major)

  Math::Matrix4 translation = Math::Matrix4::CreateTranslation(Math::Vector3(100.0f, 200.0f, 300.0f));
  const float* data = reinterpret_cast<const float*>(&translation);

  // Verify translation is in the 4th row (row-major)
  assert(ApproxEqual(data[12], 100.0f));  // _41 = translation.x
  assert(ApproxEqual(data[13], 200.0f));  // _42 = translation.y
  assert(ApproxEqual(data[14], 300.0f));  // _43 = translation.z
  assert(ApproxEqual(data[15], 1.0f));    // _44 = 1.0

  // Verify the upper 3x3 is identity for pure translation
  assert(ApproxEqual(data[0], 1.0f));   // _11
  assert(ApproxEqual(data[5], 1.0f));   // _22
  assert(ApproxEqual(data[10], 1.0f));  // _33

  // Verify off-diagonal elements are zero
  assert(ApproxEqual(data[1], 0.0f));   // _12
  assert(ApproxEqual(data[4], 0.0f));   // _21
  assert(ApproxEqual(data[3], 0.0f));   // _14

  std::cout << "  Memory layout: PASSED" << std::endl;
}

void TestMatrixAssociativity() {
  std::cout << "Testing matrix associativity..." << std::endl;

  // Create three distinct matrices
  Math::Matrix4 a = Math::Matrix4::CreateRotationX(Math::ToRadians(30.0f));
  Math::Matrix4 b = Math::Matrix4::CreateScale(Math::Vector3(2.0f, 3.0f, 1.5f));
  Math::Matrix4 c = Math::Matrix4::CreateTranslation(Math::Vector3(10.0f, 20.0f, 30.0f));

  // Test associativity: (A * B) * C == A * (B * C)
  Math::Matrix4 leftAssoc = (a * b) * c;
  Math::Matrix4 rightAssoc = a * (b * c);

  // Compare all 16 elements
  const float* left = reinterpret_cast<const float*>(&leftAssoc);
  const float* right = reinterpret_cast<const float*>(&rightAssoc);

  for (int i = 0; i < 16; ++i) {
    assert(ApproxEqual(left[i], right[i], 0.001f));
  }

  std::cout << "  Associativity: PASSED" << std::endl;
}

void TestFullTRSComposition() {
  std::cout << "Testing full TRS composition..." << std::endl;

  // Create TRS with non-trivial values
  Math::Vector3 translation(10.0f, 20.0f, 30.0f);
  Math::Quaternion rotation = Math::Quaternion::CreateFromAxisAngle(Math::Vector3::UnitZ, Math::PiOver2);  // 90 deg Z
  Math::Vector3 scale(2.0f, 3.0f, 1.0f);  // Non-uniform scale

  Math::Matrix4 trs = Math::Matrix4::CreateFromTRS(translation, rotation, scale);

  // Test point transformation
  // For point (1, 0, 0):
  // 1. Scale: (1, 0, 0) * (2, 3, 1) = (2, 0, 0)
  // 2. Rotate 90 deg Z: (2, 0, 0) -> (0, 2, 0)
  // 3. Translate: (0, 2, 0) + (10, 20, 30) = (10, 22, 30)
  Math::Vector3 result = trs.TransformPoint(Math::Vector3(1.0f, 0.0f, 0.0f));
  assert(ApproxEqual(result, Math::Vector3(10.0f, 22.0f, 30.0f)));

  // Test another point (0, 1, 0):
  // 1. Scale: (0, 1, 0) * (2, 3, 1) = (0, 3, 0)
  // 2. Rotate 90 deg Z: (0, 3, 0) -> (-3, 0, 0)
  // 3. Translate: (-3, 0, 0) + (10, 20, 30) = (7, 20, 30)
  Math::Vector3 result2 = trs.TransformPoint(Math::Vector3(0.0f, 1.0f, 0.0f));
  assert(ApproxEqual(result2, Math::Vector3(7.0f, 20.0f, 30.0f)));

  // Verify extracted components match input
  Math::Vector3 extractedTrans = trs.GetTranslation();
  assert(ApproxEqual(extractedTrans, translation));

  Math::Vector3 extractedScale = trs.GetScale();
  assert(ApproxEqual(extractedScale, scale));

  std::cout << "  Full TRS: PASSED" << std::endl;
}

void TestTransformNormal() {
  std::cout << "Testing TransformNormal with non-uniform scale..." << std::endl;

  // Non-uniform scale stretches geometry, normals need inverse-transpose
  Math::Matrix4 nonUniformScale = Math::Matrix4::CreateScale(Math::Vector3(2.0f, 1.0f, 1.0f));

  // A normal pointing in Y direction should remain unchanged by X-scale
  Math::Vector3 normalY = Math::Vector3::UnitY;
  Math::Vector3 transformedNormalY = nonUniformScale.TransformNormal(normalY);
  transformedNormalY.Normalize();
  assert(ApproxEqual(transformedNormalY, Math::Vector3::UnitY));

  // Test with a diagonal normal - this is where inverse-transpose matters
  // For a surface tilted 45 degrees in XY plane, normal = (1, 1, 0) normalized
  Math::Vector3 diagonalNormal = Math::Vector3(1.0f, 1.0f, 0.0f).Normalized();
  Math::Vector3 transformedDiag = nonUniformScale.TransformNormal(diagonalNormal);
  transformedDiag.Normalize();

  // The transformed normal should still be perpendicular to the transformed surface
  // With 2x X-scale, the surface tangent (1, -1, 0) becomes (2, -1, 0)
  // The correct normal is perpendicular to this: (1, 2, 0) normalized
  Math::Vector3 expectedNormal = Math::Vector3(1.0f, 2.0f, 0.0f).Normalized();
  assert(ApproxEqual(transformedDiag, expectedNormal, 0.01f));

  std::cout << "  TransformNormal: PASSED" << std::endl;
}

void TestEdgeCases() {
  std::cout << "Testing edge cases..." << std::endl;

  // Division by zero -> NaN/Inf
  {
    Math::Vector3 v(1.0f, 2.0f, 3.0f);
    v /= 0.0f;
    assert(!Math::IsFinite(v));
  }

  // Zero-length normalize -> NaN (DirectXMath returns QNaN for zero-length vectors)
  {
    Math::Vector3 zero = Math::Vector3::Zero;
    Math::Vector3 normalized = zero.Normalized();
    // DirectXMath XMVector3Normalize returns QNaN (quiet NaN) for zero vectors
    // Check that result is either NaN or zero (implementation-defined)
    bool isNanOrZero = !Math::IsFinite(normalized) ||
                       (normalized.x == 0.0f && normalized.y == 0.0f && normalized.z == 0.0f);
    assert(isNanOrZero);
  }

  // Singular matrix inverse -> NaN
  {
    Math::Matrix4 singular;
    singular(0, 0) = 0.0f;
    singular(1, 1) = 0.0f;
    singular(2, 2) = 0.0f;
    singular(3, 3) = 0.0f;
    Math::Matrix4 inv = singular.Inverted();
    assert(!Math::IsFinite(inv));
  }

  // Zero-axis CreateFromAxisAngle -> NaN (skipped: DirectXMath asserts in debug mode)
  // In release builds, this would return NaN quaternion
  // {
  //   Math::Quaternion q = Math::Quaternion::CreateFromAxisAngle(Math::Vector3::Zero, Math::PiOver2);
  //   assert(!Math::IsFinite(q));
  // }

  // Collinear points Plane -> degenerate normal (cross product is zero, normalized gives NaN or zero)
  {
    Math::Vector3 a(0.0f, 0.0f, 0.0f);
    Math::Vector3 b(1.0f, 0.0f, 0.0f);
    Math::Vector3 c(2.0f, 0.0f, 0.0f);  // Collinear with a and b
    Math::Plane plane(a, b, c);
    // Cross product of collinear vectors is zero, normalization result is implementation-defined
    bool isDegenerateNormal = !Math::IsFinite(plane.normal) ||
                              (plane.normal.x == 0.0f && plane.normal.y == 0.0f && plane.normal.z == 0.0f);
    assert(isDegenerateNormal);
  }

  // Lerp extrapolation (t=2 -> extrapolates beyond b)
  {
    float result = Math::Lerp(0.0f, 10.0f, 2.0f);
    assert(ApproxEqual(result, 20.0f));
  }

  // LerpClamped clamps (t=2 -> clamped to 1, so returns b)
  {
    float result = Math::LerpClamped(0.0f, 10.0f, 2.0f);
    assert(ApproxEqual(result, 10.0f));

    float resultNeg = Math::LerpClamped(0.0f, 10.0f, -1.0f);
    assert(ApproxEqual(resultNeg, 0.0f));
  }

  // Vector LerpClamped
  {
    Math::Vector3 a = Math::Vector3::Zero;
    Math::Vector3 b = Math::Vector3::One;
    Math::Vector3 result = Math::Vector3::LerpClamped(a, b, 2.0f);
    assert(ApproxEqual(result, Math::Vector3::One));
  }

  // AABB auto-flip (min > max becomes valid)
  {
    Math::AABB box(Math::Vector3(10.0f, 10.0f, 10.0f), Math::Vector3(0.0f, 0.0f, 0.0f));
    assert(ApproxEqual(box.min, Math::Vector3(0.0f, 0.0f, 0.0f)));
    assert(ApproxEqual(box.max, Math::Vector3(10.0f, 10.0f, 10.0f)));
  }

  // IntersectsSigned with origin inside sphere -> negative t
  {
    Math::Sphere sphere(Math::Vector3::Zero, 10.0f);
    Math::Ray ray(Math::Vector3::Zero, Math::Vector3::UnitZ);  // Origin inside sphere
    float distance = 0.0f;
    bool hit = Math::IntersectsSigned(ray, sphere, distance);
    assert(hit);
    assert(distance < 0.0f);  // Should be negative since we're inside
  }

  // IntersectsSigned with origin inside AABB -> negative t
  {
    Math::AABB box(Math::Vector3(-10.0f, -10.0f, -10.0f), Math::Vector3(10.0f, 10.0f, 10.0f));
    Math::Ray ray(Math::Vector3::Zero, Math::Vector3::UnitZ);  // Origin inside box
    float distance = 0.0f;
    bool hit = Math::IntersectsSigned(ray, box, distance);
    assert(hit);
    assert(distance < 0.0f);  // Should be negative since we're inside
  }

  // IsFinite / AssertFinite validation
  {
    assert(Math::IsFinite(1.0f));
    assert(!Math::IsFinite(std::numeric_limits<float>::infinity()));
    assert(!Math::IsFinite(std::nanf("")));

    Math::Vector3 finiteVec(1.0f, 2.0f, 3.0f);
    assert(Math::IsFinite(finiteVec));

    Math::Vector3 nanVec(std::nanf(""), 2.0f, 3.0f);
    assert(!Math::IsFinite(nanVec));

    Math::Quaternion finiteQuat = Math::Quaternion::Identity;
    assert(Math::IsFinite(finiteQuat));
  }

  std::cout << "  Edge cases: PASSED" << std::endl;
}

void Test2DCollision() {
  std::cout << "Testing 2D collision primitives..." << std::endl;

  // Circle construction
  Math::Circle circle(Math::Vector2(0.0f, 0.0f), 5.0f);
  assert(ApproxEqual(circle.center, Math::Vector2::Zero));
  assert(ApproxEqual(circle.radius, 5.0f));

  // Circle default constructor
  Math::Circle defaultCircle;
  assert(ApproxEqual(defaultCircle.center, Math::Vector2::Zero));
  assert(ApproxEqual(defaultCircle.radius, 0.0f));

  // Circle Contains
  assert(circle.Contains(Math::Vector2(1.0f, 1.0f)));
  assert(circle.Contains(Math::Vector2(5.0f, 0.0f)));
  assert(!circle.Contains(Math::Vector2(6.0f, 0.0f)));

  // Circle vs Circle - overlapping
  Math::Circle circle2(Math::Vector2(3.0f, 0.0f), 3.0f);
  assert(circle.Intersects(circle2));

  // Circle vs Circle - separated
  Math::Circle circle3(Math::Vector2(100.0f, 0.0f), 1.0f);
  assert(!circle.Intersects(circle3));

  // Circle vs Circle - touching
  Math::Circle circle4(Math::Vector2(10.0f, 0.0f), 5.0f);
  assert(circle.Intersects(circle4));

  // Rect construction with auto-flip
  Math::Rect rect(Math::Vector2(5.0f, 5.0f), Math::Vector2(-5.0f, -5.0f));
  assert(ApproxEqual(rect.min, Math::Vector2(-5.0f, -5.0f)));
  assert(ApproxEqual(rect.max, Math::Vector2(5.0f, 5.0f)));

  // Rect default constructor
  Math::Rect defaultRect;
  assert(ApproxEqual(defaultRect.min, Math::Vector2::Zero));
  assert(ApproxEqual(defaultRect.max, Math::Vector2::Zero));

  // Rect GetCenter / GetExtents
  assert(ApproxEqual(rect.GetCenter(), Math::Vector2::Zero));
  assert(ApproxEqual(rect.GetExtents(), Math::Vector2(5.0f, 5.0f)));

  // Rect Contains
  assert(rect.Contains(Math::Vector2(0.0f, 0.0f)));
  assert(rect.Contains(Math::Vector2(5.0f, 5.0f)));
  assert(!rect.Contains(Math::Vector2(6.0f, 0.0f)));

  // Rect vs Rect - overlapping
  Math::Rect rect2(Math::Vector2(0.0f, 0.0f), Math::Vector2(10.0f, 10.0f));
  assert(rect.Intersects(rect2));

  // Rect vs Rect - separated
  Math::Rect rect3(Math::Vector2(20.0f, 20.0f), Math::Vector2(30.0f, 30.0f));
  assert(!rect.Intersects(rect3));

  // Rect vs Circle - overlapping
  Math::Circle circleNearRect(Math::Vector2(7.0f, 0.0f), 3.0f);
  assert(rect.Intersects(circleNearRect));

  // Rect vs Circle - separated
  Math::Circle circleFarFromRect(Math::Vector2(100.0f, 100.0f), 1.0f);
  assert(!rect.Intersects(circleFarFromRect));

  // Rect vs Circle - edge touching
  Math::Circle circleEdge(Math::Vector2(8.0f, 0.0f), 3.0f);
  assert(rect.Intersects(circleEdge));

  std::cout << "  2D collision primitives: PASSED" << std::endl;
}

void TestCapsule() {
  std::cout << "Testing Capsule..." << std::endl;

  // Construction
  Math::Capsule capsule(Math::Vector3(0.0f, 0.0f, 0.0f), Math::Vector3(0.0f, 10.0f, 0.0f), 2.0f);
  assert(ApproxEqual(capsule.start, Math::Vector3::Zero));
  assert(ApproxEqual(capsule.end, Math::Vector3(0.0f, 10.0f, 0.0f)));
  assert(ApproxEqual(capsule.radius, 2.0f));

  // Default constructor
  Math::Capsule defaultCapsule;
  assert(ApproxEqual(defaultCapsule.start, Math::Vector3::Zero));
  assert(ApproxEqual(defaultCapsule.end, Math::Vector3::Zero));
  assert(ApproxEqual(defaultCapsule.radius, 0.0f));

  // Contains - point near segment
  assert(capsule.Contains(Math::Vector3(1.0f, 5.0f, 0.0f)));
  assert(capsule.Contains(Math::Vector3(0.0f, 5.0f, 0.0f)));

  // Contains - point far from segment
  assert(!capsule.Contains(Math::Vector3(10.0f, 5.0f, 0.0f)));

  // Contains - point near endpoint
  assert(capsule.Contains(Math::Vector3(0.0f, -1.5f, 0.0f)));
  assert(!capsule.Contains(Math::Vector3(0.0f, -3.0f, 0.0f)));

  // Intersects with Sphere - overlapping
  Math::Sphere sphere(Math::Vector3(4.0f, 5.0f, 0.0f), 3.0f);
  assert(capsule.Intersects(sphere));

  // Intersects with Sphere - separated
  Math::Sphere sphereFar(Math::Vector3(100.0f, 5.0f, 0.0f), 1.0f);
  assert(!capsule.Intersects(sphereFar));

  // Capsule vs Capsule - overlapping (parallel capsules)
  Math::Capsule capsule2(Math::Vector3(3.0f, 0.0f, 0.0f), Math::Vector3(3.0f, 10.0f, 0.0f), 2.0f);
  assert(capsule.Intersects(capsule2));

  // Capsule vs Capsule - separated
  Math::Capsule capsule3(Math::Vector3(100.0f, 0.0f, 0.0f), Math::Vector3(100.0f, 10.0f, 0.0f), 1.0f);
  assert(!capsule.Intersects(capsule3));

  // Capsule vs Capsule - crossing (perpendicular)
  Math::Capsule capsule4(Math::Vector3(-5.0f, 5.0f, 0.0f), Math::Vector3(5.0f, 5.0f, 0.0f), 1.0f);
  assert(capsule.Intersects(capsule4));

  std::cout << "  Capsule: PASSED" << std::endl;
}

void TestViewProjectionMatrices() {
  std::cout << "Testing view/projection matrices..." << std::endl;

  // LookAt matrix
  Math::Matrix4 view = Math::Matrix4::CreateLookAt(Math::Vector3(0.0f, 0.0f, -10.0f),  // eye
    Math::Vector3::Zero,                                                               // target
    Math::Vector3::Up                                                                  // up
  );

  // The view matrix should transform world origin to be in front of the camera
  Math::Vector3 originInView = view.TransformPoint(Math::Vector3::Zero);
  assert(ApproxEqual(originInView.z, 10.0f));  // Origin should be 10 units in front

  // Perspective projection
  Math::Matrix4 proj = Math::Matrix4::CreatePerspectiveFOV(Math::ToRadians(60.0f), 16.0f / 9.0f, 0.1f, 1000.0f);

  // Check that projection matrix has expected structure (non-zero elements)
  assert(!Math::NearZero(proj(0, 0)));
  assert(!Math::NearZero(proj(1, 1)));
  assert(!Math::NearZero(proj(2, 2)));
  assert(!Math::NearZero(proj(2, 3)));

  // Orthographic projection
  Math::Matrix4 ortho = Math::Matrix4::CreateOrthographic(100.0f, 100.0f, 0.1f, 1000.0f);
  assert(!Math::NearZero(ortho(0, 0)));
  assert(!Math::NearZero(ortho(1, 1)));

  std::cout << "  View/Projection matrices: PASSED" << std::endl;
}

//=============================================================================
// Main
//=============================================================================

int main() {
  std::cout << "=== Math Library Tests ===" << std::endl;
  std::cout << std::endl;

  TestUtilityFunctions();
  TestVector2();
  TestVector3();
  TestVector4();
  TestMatrix3();
  TestMatrix4();
  TestMatrixMemoryLayout();
  TestMatrixAssociativity();
  TestFullTRSComposition();
  TestTransformNormal();
  TestQuaternion();
  TestCollisionPrimitives();
  Test2DCollision();
  TestCapsule();
  TestIntersections();
  TestViewProjectionMatrices();
  TestEdgeCases();

  std::cout << std::endl;
  std::cout << "=== All tests PASSED! ===" << std::endl;

  return 0;
}
