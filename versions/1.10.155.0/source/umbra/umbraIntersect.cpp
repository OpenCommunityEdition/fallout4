#include "f4_common.h"
#include <stdlib.h>
#include <intrin.h>
#include <math.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <algorithm>

// @f4 0x14291dab0
// ?getClipMask@@YAIAEBVAABB@Umbra@@AEBVVector3@2@@Z
namespace f4m_14291dac0 {
// Umbra float vector and axis-aligned box.
struct UmbraVec3
{
    float x, y, z;
};

struct UmbraAABB
{
    UmbraVec3 mn, mx;
};

inline int SignBit(const float& value, int mask)
{
    return (*reinterpret_cast<const int*>(&value) >> 31) & mask;
}

// src: reasoned name (sets one bit for each box plane the point lies outside of)
int UmbraAABB_ComputeOutcode(const UmbraAABB& box, const UmbraVec3& p)
{
    float maxX = box.mx.x - p.x;
    float maxY = box.mx.y - p.y;
    float maxZ = box.mx.z - p.z;
    float minX = p.x - box.mn.x;
    float minY = p.y - box.mn.y;
    float minZ = p.z - box.mn.z;
    return SignBit(maxX, 1) | SignBit(maxY, 2) | SignBit(maxZ, 4) | SignBit(minX, 8) | SignBit(minY, 0x10) |
           SignBit(minZ, 0x20);
}
}   // namespace f4m_14291dac0

// @f4 0x14291dc30
// ?intersect@Umbra@@YA_NAEBULineSegment@1@AEBUQuad@1@@Z
namespace f4m_14291dc40 {
namespace Umbra {
class Vector3 {
public:
    float x, y, z;

    Vector3 operator-(const Vector3& rhs) const {
        Vector3 result;
        result.x = x - rhs.x;
        result.y = y - rhs.y;
        result.z = z - rhs.z;
        return result;
    }
};

struct LineSegment {
    Vector3 start, end;
};

struct Quad { Vector3 a, b, c, d; };

static __forceinline float signedVolume(const Vector3& a, const Vector3& b, const Vector3& c, const Vector3& origin) {
    Vector3 u = a - origin;
    Vector3 v = b - origin;
    Vector3 w = c - origin;
    return u.x * (v.y * w.z - v.z * w.y)
         + v.x * (u.z * w.y - u.y * w.z)
         + w.x * (u.y * v.z - u.z * v.y);
}

// The sign bit distinguishes the two signed zeros on the boundary.
static __forceinline unsigned nonnegative(float value) {
    union { float volume; unsigned bits; } sign;
    sign.volume = value;
    return ~(sign.bits >> 31) & 1;
}

// src: PDB 1.10.155 0x14291dc40
bool intersect(const LineSegment& segment, const Quad& quad) {
    float startSideVolume = signedVolume(quad.a, quad.b, quad.c, segment.start);
    float endSideVolume = signedVolume(quad.a, quad.b, quad.c, segment.end);
    unsigned startSide = nonnegative(startSideVolume);
    unsigned endSide = nonnegative(endSideVolume);

    if (startSide != endSide) {
        bool first = nonnegative(signedVolume(segment.start, segment.end, quad.a, quad.b)) != 0;
        bool second = nonnegative(signedVolume(segment.start, segment.end, quad.b, quad.c)) != 0;
        bool third = nonnegative(signedVolume(segment.start, segment.end, quad.c, quad.d)) != 0;
        bool fourth = nonnegative(signedVolume(segment.start, segment.end, quad.d, quad.a)) != 0;
        if (first == second && first == third && first == fourth)
            return true;
    }
    return false;
}

}
}   // namespace f4m_14291dc40

// @f4 0x14291e1f0
// ?intersect@Umbra@@YA_NAEBUSphere@1@AEBUTriangle@1@@Z
namespace f4m_14291e200 {
struct Point3 {
    float x, y, z;
    Point3(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
    Point3(const Point3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

    Point3 operator-(const Point3& rhs) const {
        return Point3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    Point3 operator*(float scale) const {
        Point3 result = *this;
        result.x *= scale;
        result.y *= scale;
        result.z *= scale;
        return result;
    }


    Point3 cross(const Point3& rhs) const {
        return Point3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z, x * rhs.y - y * rhs.x);
    }
};

static inline float dot(const Point3& lhs, const Point3& rhs) {
        return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
}

struct Sphere3 {
    Point3 center;
    float radius;
};

struct Triangle3 {
    Point3 vertices[3];
};

bool Umbra_intersect(const Sphere3& sphere, const Triangle3& triangle) {
    const Point3 a = triangle.vertices[0] - sphere.center;
    const Point3 b = triangle.vertices[1] - sphere.center;
    const Point3 c = triangle.vertices[2] - sphere.center;
    const float radiusSquared = sphere.radius * sphere.radius;
    const Point3 normal = (b - a).cross(c - a);
    const float distance = dot(a, normal);
    if (distance * distance > radiusSquared * dot(normal, normal))
        return false;

    // Reject a separating plane through a vertex.
    const float aa = dot(a, a);
    const float ab = dot(a, b);
    const float ac = dot(a, c);
    const float bb = dot(b, b);
    const float bc = dot(b, c);
    const float cc = dot(c, c);
    if (aa > radiusSquared && ab > aa && ac > aa)
        return false;
    if (bb > radiusSquared && ab > bb && bc > bb)
        return false;
    if (cc > radiusSquared && ac > cc && bc > cc)
        return false;

    // Scaled projections avoid division by the squared edge lengths.
    const Point3 edgeAB = b - a;
    const Point3 edgeBC = c - b;
    const Point3 edgeCA = a - c;
    const float d1 = ab - aa;
    const float d2 = bc - bb;
    const float d3 = ac - cc;
    const float e1 = dot(edgeAB, edgeAB);
    const float e2 = dot(edgeBC, edgeBC);
    const float e3 = dot(edgeCA, edgeCA);
    const Point3 q1 = a * e1 - edgeAB * d1;
    const Point3 q2 = b * e2 - edgeBC * d2;
    const Point3 q3 = c * e3 - edgeCA * d3;
    const Point3 qc = c * e1 - q1;
    const Point3 qa = a * e2 - q2;
    const Point3 qb = b * e3 - q3;

    if (dot(q1, q1) > radiusSquared * e1 * e1 && dot(q1, qc) > 0)
        return false;
    if (dot(q2, q2) > radiusSquared * e2 * e2 && dot(q2, qa) > 0)
        return false;
    if (dot(q3, q3) > radiusSquared * e3 * e3 && dot(q3, qb) > 0)
        return false;
    return true;
}
}   // namespace f4m_14291e200

// @f4 0x14291e930
// ?intersect@Umbra@@YA_NAEBVAABB@1@0@Z
namespace f4m_14291e940 {
// src: reasoned name (Umbra visibility library): true when two axis-aligned boxes,
// each stored as {min.x, min.y, min.z, max.x, max.y, max.z}, overlap or touch.
bool UmbraAABBOverlaps(const float* boxA, const float* boxB)
{
    if (boxA[0] <= boxB[3] && boxA[1] <= boxB[4] && boxA[2] <= boxB[5] &&
        boxB[0] <= boxA[3] && boxB[1] <= boxA[4] && boxB[2] <= boxA[5]) {
        return true;
    }
    return false;
}
}   // namespace f4m_14291e940

// @f4 0x14291e980
// ?intersect@Umbra@@YA_NAEBVAABB@1@AEBULineSegment@1@@Z
namespace f4m_14291e990 {
struct Point3 {
    float x, y, z;
    Point3() {}
    Point3(const Point3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    Point3 operator+(const Point3& rhs) const {
        Point3 result = *this;
        result.x += rhs.x;
        result.y += rhs.y;
        result.z += rhs.z;
        return result;
    }
    Point3 operator-(const Point3& rhs) const {
        Point3 result = *this;
        result.z -= rhs.z;
        result.y -= rhs.y;
        result.x -= rhs.x;
        return result;
    }
    Point3 operator*(float scale) const {
        Point3 result = *this;
        result.z *= scale;
        result.y *= scale;
        result.x *= scale;
        return result;
    }
};

struct Bounds3 {
    Point3 minimum, maximum;
};
struct Segment3 {
    Point3 start, end;
};

bool Umbra_intersect_2(const Bounds3& bounds, const Segment3& segment) {
    Point3 extent;
    extent.x = (bounds.maximum.x - bounds.minimum.x) * 0.5f;
    extent.y = (bounds.maximum.y - bounds.minimum.y) * 0.5f;
    extent.z = (bounds.maximum.z - bounds.minimum.z) * 0.5f;
    Point3 center = (bounds.minimum + bounds.maximum) * 0.5f;
    Point3 half = (segment.end - segment.start) * 0.5f;
    Point3 offset = (segment.start + half) - center;
    Point3 magnitude;
    magnitude.x = fabsf(half.x);
    magnitude.y = fabsf(half.y);
    magnitude.z = fabsf(half.z);
    if (fabsf(offset.x) > extent.x + magnitude.x)
        return false;
    if (fabsf(offset.y) > extent.y + magnitude.y)
        return false;
    if (fabsf(offset.z) > extent.z + magnitude.z)
        return false;
    if (fabsf(half.y * offset.z - half.z * offset.y) > extent.z * magnitude.y + extent.y * magnitude.z)
        return false;
    if (fabsf(half.z * offset.x - half.x * offset.z) > extent.z * magnitude.x + extent.x * magnitude.z)
        return false;
    if (fabsf(half.x * offset.y - half.y * offset.x) > extent.y * magnitude.x + extent.x * magnitude.y)
        return false;
    return true;
}
}   // namespace f4m_14291e990

// @f4 0x14291ebe0
// ?intersect@Umbra@@YA_NAEBVAABB@1@AEBUQuad@1@@Z
namespace f4m_14291ebf0 {
namespace Umbra {

class Vector3 {
public:
  float v[3];
  Vector3() {}
  Vector3(float x, float y, float z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
  }
  Vector3(const Vector3 &rhs) {
    v[0] = rhs.v[0];
    v[1] = rhs.v[1];
    v[2] = rhs.v[2];
  }
  Vector3 operator+(const Vector3 &rhs) const {
    Vector3 result = *this;
    result.v[0] += rhs.v[0];
    result.v[1] += rhs.v[1];
    result.v[2] += rhs.v[2];
    return result;
  }
  Vector3 operator-(const Vector3 &rhs) const {
    Vector3 result = *this;
    result.v[2] -= rhs.v[2];
    result.v[1] -= rhs.v[1];
    result.v[0] -= rhs.v[0];
    return result;
  }
  Vector3 cross(const Vector3 &b) const {
    return Vector3(v[1] * b.v[2] - v[2] * b.v[1], v[2] * b.v[0] - v[0] * b.v[2],
                   v[0] * b.v[1] - v[1] * b.v[0]);
  }
  Vector3 operator*(float scale) const {
    Vector3 result = *this;
    result.v[2] *= scale;
    result.v[1] *= scale;
    result.v[0] *= scale;
    return result;
  }
};

class AABB {
public:
  Vector3 minimum, maximum;
};
struct LineSegment {
  Vector3 start, end;
  LineSegment(const Vector3 &a, const Vector3 &b) : start(a), end(b) {}
};

// @f4-second-body 0x14291e990
bool Umbra_intersect_2(const AABB &bounds, const LineSegment &segment) {
  Vector3 extent;
  extent.v[0] = (bounds.maximum.v[0] - bounds.minimum.v[0]) * 0.5f;
  extent.v[1] = (bounds.maximum.v[1] - bounds.minimum.v[1]) * 0.5f;
  extent.v[2] = (bounds.maximum.v[2] - bounds.minimum.v[2]) * 0.5f;
  Vector3 center = (bounds.minimum + bounds.maximum) * 0.5f;
  Vector3 half = (segment.end - segment.start) * 0.5f;
  Vector3 offset = (segment.start + half) - center;
  Vector3 magnitude;
  magnitude.v[0] = fabsf(half.v[0]);
  magnitude.v[1] = fabsf(half.v[1]);
  magnitude.v[2] = fabsf(half.v[2]);
  if (fabsf(offset.v[0]) > extent.v[0] + magnitude.v[0])
    return false;
  if (fabsf(offset.v[1]) > extent.v[1] + magnitude.v[1])
    return false;
  if (fabsf(offset.v[2]) > extent.v[2] + magnitude.v[2])
    return false;
  if (fabsf(half.v[1] * offset.v[2] - half.v[2] * offset.v[1]) >
      extent.v[2] * magnitude.v[1] + extent.v[1] * magnitude.v[2])
    return false;
  if (fabsf(half.v[2] * offset.v[0] - half.v[0] * offset.v[2]) >
      extent.v[2] * magnitude.v[0] + extent.v[0] * magnitude.v[2])
    return false;
  if (fabsf(half.v[0] * offset.v[1] - half.v[1] * offset.v[0]) >
      extent.v[1] * magnitude.v[0] + extent.v[0] * magnitude.v[1])
    return false;
  return true;
}
struct Quad {
  Vector3 vertices[4];
};

extern bool Umbra_intersect_3(const LineSegment &, const Quad &);

static inline int floatBits(float value) {
  union {
    float value;
    int bits;
  } number;
  number.value = value;
  return number.bits;
}
static __forceinline unsigned getClipMask(const AABB &box,
                                          const Vector3 &point) {

  return ((floatBits(box.maximum.v[0] - point.v[0]) >> 31) & 1) |
         ((floatBits(box.maximum.v[1] - point.v[1]) >> 31) & 2) |
         ((floatBits(box.maximum.v[2] - point.v[2]) >> 31) & 4) |
         ((floatBits(point.v[0] - box.minimum.v[0]) >> 31) & 8) |
         ((floatBits(point.v[1] - box.minimum.v[1]) >> 31) & 16) |
         ((floatBits(point.v[2] - box.minimum.v[2]) >> 31) & 32);
}
// src: PC_PDB_2019 0x14291ebf0
bool intersect(const AABB &box, const Quad &quad) {
  const Vector3 *p = quad.vertices;
  const Vector3 &corner0 = p[0];
  unsigned a = getClipMask(box, corner0);
  if (!a)
    return true;
  const Vector3 &corner1 = p[1];
  unsigned b = getClipMask(box, corner1);
  if (!b)
    return true;
  const Vector3 &corner2 = p[2];
  unsigned c = getClipMask(box, corner2);
  if (!c)
    return true;
  const Vector3 &corner3 = p[3];
  unsigned d = getClipMask(box, corner3);
  if (!d)
    return true;
  if (a & b & c & d)
    return false;
  if (Umbra_intersect_2(box, LineSegment(corner0, corner1)) ||
      Umbra_intersect_2(box, LineSegment(corner1, corner2)) ||
      Umbra_intersect_2(box, LineSegment(corner2, corner3)) ||
      Umbra_intersect_2(box, LineSegment(corner3, corner0)))
    return true;
  Vector3 ac;
  ac.v[0] = corner2.v[0] - corner0.v[0];
  ac.v[1] = corner2.v[1] - corner0.v[1];
  ac.v[2] = corner2.v[2] - corner0.v[2];
  Vector3 ab = corner1 - corner0;
  Vector3 normal = ab.cross(ac);
  Vector3 nearCorner(0, 0, 0), farCorner(0, 0, 0);
  for (int axis = 0; axis < 3; ++axis) {
    if (!(unsigned(floatBits(normal.v[axis])) & 0x80000000u)) {
      nearCorner.v[axis] = box.minimum.v[axis];
      farCorner.v[axis] = box.maximum.v[axis];
    } else {
      farCorner.v[axis] = box.minimum.v[axis];
      nearCorner.v[axis] = box.maximum.v[axis];
    }
  }
  return Umbra_intersect_3(LineSegment(nearCorner, farCorner), quad);
}
} // namespace Umbra
}   // namespace f4m_14291ebf0

// @f4 0x14291f1c0
// ?intersect@Umbra@@YA_NAEBVAABB@1@AEBUSphere@1@@Z
namespace f4m_14291f1d0 {
// src: UmbraAABB_ComputeOutcode symbol.
struct UmbraVec3
{
    float coordinates[3];

    UmbraVec3(float x, float y, float z)
    {
        coordinates[0] = x;
        coordinates[1] = y;
        coordinates[2] = z;
    }

    UmbraVec3 operator-(const UmbraVec3& other) const
    {
        return UmbraVec3(coordinates[0] - other.coordinates[0],
                         coordinates[1] - other.coordinates[1],
                         coordinates[2] - other.coordinates[2]);
    }

    float operator[](int axis) const
    {
        return coordinates[axis];
    }
};

// src: UmbraAABB_ComputeOutcode symbol.
struct UmbraAABB
{
    UmbraVec3 minimum;
    UmbraVec3 maximum;
};

// src: reasoned from the center and radius of the sphere.
struct UmbraSphere
{
    UmbraVec3 center;
    float radius;

    bool OverlapsDisplacementRange(const UmbraVec3& minDelta, const UmbraVec3& maxDelta,
                                   float& distanceSquared) const;
};

// src: reasoned from the sphere and axis-aligned box intersection test.
bool Umbra_intersect_4(const UmbraAABB& box, const UmbraSphere& sphere)
{
    // Q14: Initialize the accumulator before constructing the two displacement vectors.
    float distanceSquared = 0.0f;
    const UmbraVec3 minDelta = sphere.center - box.minimum;
    const UmbraVec3 maxDelta = sphere.center - box.maximum;

    return sphere.OverlapsDisplacementRange(minDelta, maxDelta, distanceSquared);
}

// src: reasoned from the checks against the sphere radius in box-centered intervals.
inline bool UmbraSphere::OverlapsDisplacementRange(const UmbraVec3& minDelta, const UmbraVec3& maxDelta,
                                                   float& distanceSquared) const
{
    for (int axis = 0; axis < 3; ++axis) {
        if (minDelta[axis] < 0.0f) {
            if (minDelta[axis] < -radius)
                return false;
            distanceSquared += minDelta[axis] * minDelta[axis];
        } else if (maxDelta[axis] > 0.0f) {
            if (maxDelta[axis] > radius)
                return false;
            distanceSquared += maxDelta[axis] * maxDelta[axis];
        }
    }

    return distanceSquared <= radius * radius;
}
}   // namespace f4m_14291f1d0

// @f4 0x14291f2a0
// ?intersect@Umbra@@YA_NAEBVVector4@1@AEBUTriangle@1@@Z
namespace f4m_14291f2b0 {
namespace Umbra {

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

struct Vector3
{
    float x;
    float y;
    float z;
};

struct Triangle
{
    Vector3 v[3];
};

}

static inline float dot(const Umbra::Vector4& p, const Umbra::Vector3& v)
{
    return p.x * v.x + p.y * v.y + p.z * v.z + p.w;
}

static inline uint32_t fsign(float f)
{
    return ~(*reinterpret_cast<uint32_t*>(&f) >> 31);
}

// src: PC_PDB_2019 0x14291f2b0
bool Umbra_intersect_5(const Umbra::Vector4& plane, const Umbra::Triangle& triangle)
{
    const Umbra::Vector3& v0 = triangle.v[0];
    const Umbra::Vector3& v1 = triangle.v[1];
    const Umbra::Vector3& v2 = triangle.v[2];
    float dist0 = dot(plane, v0);
    float dist1 = dot(plane, v1);
    if ((fsign(dist0) ^ fsign(dist1)) & 1)
        return true;
    float dist2 = dot(plane, v2);
    uint8_t s0 = static_cast<uint8_t>(fsign(dist0));
    uint8_t s2 = static_cast<uint8_t>(fsign(dist2));
    uint8_t result = static_cast<uint8_t>((s0 ^ s2) & 1);
    if (result)
        return true;
    return false;
}
}   // namespace f4m_14291f2b0

// @f4 0x14291f390
// ?intersect@Umbra@@YA_NAEBVVector4@1@AEBVAABB@1@@Z
namespace f4m_14291f3a0 {
// Plane / AABB straddle test (Umbra-style math helpers).

inline uint32_t floatBitPattern(float f) { return *(uint32_t*)&f; }
inline uint32_t isPositiveBit(float f) { return ~(floatBitPattern(f) >> 31) & 1; }

struct Vector3_14291f3a0 {
    Vector3_14291f3a0() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3_14291f3a0(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }
    float x, y, z;
};

struct Vector4_14291f3a0 {
    float x, y, z, w;
};

struct AABB_14291f3a0 {
    Vector3_14291f3a0 mn;
    Vector3_14291f3a0 mx;
};

inline float dot(const Vector3_14291f3a0& a, const Vector3_14291f3a0& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

bool Umbra_intersect_6(const Vector4_14291f3a0& plane, const AABB_14291f3a0& box)
{
    Vector3_14291f3a0 vNegative;
    Vector3_14291f3a0 vPositive;
    Vector3_14291f3a0 n(plane.x, plane.y, plane.z);
    for (int i = 0; i < 3; i++) {
        if (!(floatBitPattern(n[i]) & 0x80000000)) {
            vNegative[i] = box.mn[i];
            vPositive[i] = box.mx[i];
        } else {
            vPositive[i] = box.mn[i];
            vNegative[i] = box.mx[i];
        }
    }
    float dNegative = dot(vNegative, n) + plane.w;
    float dPositive = dot(vPositive, n) + plane.w;
    return (isPositiveBit(dNegative) ^ isPositiveBit(dPositive)) != 0;
}
}   // namespace f4m_14291f3a0
