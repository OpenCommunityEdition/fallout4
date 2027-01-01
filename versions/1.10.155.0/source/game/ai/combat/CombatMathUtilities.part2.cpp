#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <float.h>
#include <cmath>
#include <cfloat>
#include "BSTArray.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x1408c4e50
// CombatMathUtilities::CheckIntersection   combatmathutilities.cpp:98
namespace f4m_1408c4e60 {
struct Ray_1408c4e60
{
    float origin[3];
    float dir[3];
};

struct Box_1408c4e60
{
    float pad0;
    float mn[3];
    float mx[3];
};

extern float DAT_142c4b1f4;
extern float DAT_142c48d68;
extern float DAT_142c48d60;

bool CombatMathUtilities_CheckIntersection(const Ray_1408c4e60* ray, const Box_1408c4e60* box)
{
    float tmin = DAT_142c4b1f4;
    float tmax = DAT_142c48d68;
    bool ok = true;
    for (uint32_t i = 0; i < 3 && ok; ++i)
    {
        float d = ray->dir[i];
        if (d != 0.0f)
        {
            float inv = DAT_142c48d60 / d;
            float t1 = (box->mn[i] - ray->origin[i]) * inv;
            float t2 = (box->mx[i] - ray->origin[i]) * inv;
            float lo = t1 < t2 ? t1 : t2;
            tmin = tmin > lo ? tmin : lo;
            float hi = t1 > t2 ? t1 : t2;
            tmax = tmax < hi ? tmax : hi;
            ok = tmax >= tmin;
        }
        else
        {
            float o = ray->origin[i];
            if (o < box->mn[i] || o > box->mx[i])
                ok = false;
        }
    }
    return ok;
}
}   // namespace f4m_1408c4e60

// @f4 0x1408c5010
// CombatMathUtilities::CheckIntersection   combatmathutilities.cpp:138
namespace f4m_1408c5020 {
class CombatMathUtilities
{
public:
    class NiPoint3
    {
    public:
        float x;
        float y;
        float z;

        float Dot(const NiPoint3& arOther) const
        {
            return x * arOther.x + y * arOther.y + z * arOther.z;
        }
    };

    class LineSegment
    {
    public:
        NiPoint3 Start;
        NiPoint3 Vector;
        float fSquaredLength;
    };

    class Plane
    {
    public:
        NiPoint3 Normal;
        float fPosition;
    };

    static bool CheckIntersection(LineSegment const& arLineSegment, Plane const& arPlane);
};

// src: PC_PDB_2019 0x1408c5020
bool CombatMathUtilities::CheckIntersection(LineSegment const& arLineSegment, Plane const& arPlane)
{
    bool bResult = false;
    float fDenom = arLineSegment.Vector.Dot(arPlane.Normal);
    if (fabsf(fDenom) > 0.0f)
    {
        float fT = -((arLineSegment.Start.Dot(arPlane.Normal) - arPlane.fPosition) / fDenom);
        if (fT < 1.0f)
        {
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1408c5020

// @f4 0x1408c50b0
// CombatMathUtilities::CheckIntersection   combatmathutilities.cpp:148
namespace f4m_1408c50c0 {
extern float DAT_142c48d60;

struct Ray1408c50c0 {
    float origin[3];      
    float direction[3];   
};

struct Bounds1408c50c0 {
    float unk00;          
    float minimum[3];     
    float maximum[3];     
};

bool CombatMathUtilities_CheckIntersection_2(const Ray1408c50c0* ray, const Bounds1408c50c0* bounds)
{
    const float one = DAT_142c48d60;
    float upper = 0.0f;
    float lower = one;
    bool cont = true;

    for (uint32_t i = 0; i < 3; ++i) {
        if (!cont)
            break;

        const float denom = ray->direction[i];
        if (denom) {
            const float inv = one / denom;
            const float t1 = (bounds->minimum[i] - ray->origin[i]) * inv;
            const float t2 = (bounds->maximum[i] - ray->origin[i]) * inv;

            float small;
            if (t1 < t2)
                small = t1;
            else
                small = t2;
            if (upper <= small)
                upper = small;

            float large = t1;
            if (t1 <= t2)
                large = t2;
            if (lower >= large)
                lower = large;

            cont = (lower >= upper);
        } else {
            const float pos = ray->origin[i];
            if (pos < bounds->minimum[i] || pos > bounds->maximum[i])
                cont = false;
        }
    }
    return cont;
}
}   // namespace f4m_1408c50c0

// @f4 0x1408c5860
// CombatMathUtilities::CalculateDistance   combatmathutilities.cpp:360
namespace f4m_1408c5870 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The distance from the segment to the sphere's surface, or 0 when they touch.
float CombatMathUtilities_CalculateDistance(const float* segment, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(segment, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c5870

// @f4 0x1408c5960
// CombatMathUtilities::CalculateDistance   combatmathutilities.cpp:392
namespace f4m_1408c5970 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-distance template). The distance from the point to the capsule's
// surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistance_2(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c5970

// @f4 0x1408c59b0
// CombatMathUtilities::CalculateDistance   combatmathutilities.cpp:402
namespace f4m_1408c59c0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the capsule and the sphere, or 0 when they overlap.
float CombatMathUtilities_CalculateDistance_3(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c59c0

// @f4 0x1408c5a10
// CombatMathUtilities::CalculateDistance   combatmathutilities.cpp:414
namespace f4m_1408c5a20 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_2(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistance_4(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_2(capsuleFirst->segment, capsuleSecond->segment);
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c5a20

// @f4 0x1408c5a70
// CombatMathUtilities::CalculateDistance   combatmathutilities.cpp:426
namespace f4m_1408c5a80 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& arRhs) {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }
};

namespace CombatMathUtilities {
    template<class T>
    class ShapeT {
    public:
        int uiUnknown00;  // meaning unknown
    };

    class LineSegment {
    public:
        NiPoint3 Start;
        NiPoint3 Vector;
        float fSquaredLength;
    };

    class Parallelogram {
    public:
        LineSegment Segment;     // guessed name
        NiPoint3 Translation;    // guessed name
    };

    class Capsule : public ShapeT<Capsule> {
    public:
        LineSegment Segment;
        float fRadius;
    };

    template<class T>
    class SweptShape : public ShapeT<SweptShape<T> > {
    public:
        T mShape;
        NiPoint3 Translation;
    };

    float CalculateDistanceSquared(const Parallelogram& arParallelogram, const LineSegment& arSegment);
    float CalculateDistance(const SweptShape<Capsule>& arSweptCapsule, const Capsule& arCapsule);
}

// src: PC_PDB_2019 0x1408c5a80
float CombatMathUtilities::CalculateDistance(const SweptShape<Capsule>& arSweptCapsule, const Capsule& arCapsule)
{
    Parallelogram parallelogram;
    parallelogram.Segment = arSweptCapsule.mShape.Segment;
    parallelogram.Translation = arSweptCapsule.Translation;

    float fDistanceSquared = CalculateDistanceSquared(parallelogram, arCapsule.Segment);
    float fRadius = arSweptCapsule.mShape.fRadius + arCapsule.fRadius;
    if (fDistanceSquared <= fRadius * fRadius)
        return 0.0f;
    return sqrtf(fDistanceSquared) - fRadius;
}
}   // namespace f4m_1408c5a80

// @f4 0x1408c5b30
// CombatMathUtilities::CalculateDistance   combatmathutilities.cpp:439
namespace f4m_1408c5b40 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistance_5(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_1408c5b40

// @f4 0x1408c5b60
// CombatMathUtilities::CalculateDistance   combatmathutilities.cpp:449
namespace f4m_1408c5b70 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistance_6(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c5b70

// @f4 0x1408c5ba0
// CombatMathUtilities::CalculateDistance   combatmathutilities.cpp:459
namespace f4m_1408c5bb0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_4(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistance_7(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_1408c5bb0

// @f4 0x1408c5bd0
// CombatMathUtilities::CalculateDistance   combatmathutilities.cpp:469
namespace f4m_1408c5be0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_4(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistance_8(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c5be0

// @f4 0x1408c5c10
// CombatMathUtilities::CalculateDistance   combatmathutilities.cpp:479
namespace f4m_1408c5c20 {
float CombatMathUtilities_CalculateDistanceSquared_5(const void* first, const void* second);  // squared distance between the two shapes

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistance_9(const void* shapeA, const void* shapeB)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_5(shapeA, shapeB);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_1408c5c20

// @f4 0x1408c5c40
// CombatMathUtilities::CalculateDistance   combatmathutilities.cpp:489
namespace f4m_1408c5c50 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_6(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistance_10(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_1408c5c50

// @f4 0x1408c5c70
// CombatMathUtilities::CalculateDistance   combatmathutilities.cpp:499
namespace f4m_1408c5c80 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_6(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistance_11(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1408c5c80

// @f4 0x1408c5f40
// CombatMathUtilities::CalculateDistanceSquared   combatmathutilities.cpp:571
namespace f4m_1408c5f50 {
struct SegmentPoint {
    float x, y, z;
    SegmentPoint(const SegmentPoint& other) : x(other.x), y(other.y), z(other.z) {}
    SegmentPoint(float x, float y, float z) : x(x), y(y), z(z) {}

    SegmentPoint operator-(const SegmentPoint& rhs) const {
        return SegmentPoint(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    SegmentPoint operator+(const SegmentPoint& rhs) const {
        return SegmentPoint(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    SegmentPoint operator*(float scale) const {
        return SegmentPoint(x * scale, y * scale, z * scale);
    }

    float Dot(const SegmentPoint& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct LineSegment {
    SegmentPoint origin, direction;
    float lengthSquared;
    SegmentPoint Direction() const { return direction; }
};

static inline float ClampFraction(float t)
{
    if (t > 1.0f)
        return 1.0f;
    if (t < 0.0f)
        return 0.0f;
    return t;
}

// src: reasoned from the clamped closest points on both segments
float SegmentDistanceSquared(const LineSegment& a, const LineSegment& b)
{
    const SegmentPoint offset = a.origin - b.origin;
    const float firstLengthSquared = a.lengthSquared;
    const float secondLengthSquared = b.lengthSquared;
    const float uv = a.direction.Dot(b.direction);
    const float determinant = firstLengthSquared * secondLengthSquared - uv * uv;
    const float uw = a.Direction().Dot(offset);
    const float vw = b.Direction().Dot(offset);
    float s = 0.0f;
    if (determinant > 1.0e-4f)
        s = ClampFraction((uv * vw - b.lengthSquared * uw) / determinant);
    float t = s * uv + vw;
    if (t < 0.0f) {
        t = 0.0f;
        s = ClampFraction(-uw / firstLengthSquared);
    } else if (t > secondLengthSquared) {
        t = 1.0f;
        s = ClampFraction((uv - uw) / firstLengthSquared);
    } else {
        t /= secondLengthSquared;
    }
    SegmentPoint nearestA = a.origin + a.Direction() * s;
    SegmentPoint nearestB = b.origin + b.Direction() * t;
    SegmentPoint separation = nearestA - nearestB;
    return separation.Dot(separation);
}
}   // namespace f4m_1408c5f50

// @f4 0x1408c7290
// CombatMathUtilities::CalculateAverageDistance   combatmathutilities.cpp:858
namespace f4m_1408c72a0 {
struct SegmentPoint {
    float x, y, z;
    SegmentPoint(const SegmentPoint& other) : x(other.x), y(other.y), z(other.z) {}
    SegmentPoint(float x, float y, float z) : x(x), y(y), z(z) {}

    SegmentPoint operator-(const SegmentPoint& rhs) const {
        return SegmentPoint(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    SegmentPoint operator+(const SegmentPoint& rhs) const {
        return SegmentPoint(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    SegmentPoint operator*(float scale) const {
        return SegmentPoint(x * scale, y * scale, z * scale);
    }

    float Length() const { return sqrtf(Dot(*this)); }

    float Dot(const SegmentPoint& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct LineSegment {
    SegmentPoint origin, direction;
    float lengthSquared;
};

// src: reasoned from the weighted distances sampled along the segment
float SegmentAverageDistance(const LineSegment& segment, const SegmentPoint& point)
{
    const SegmentPoint fromStart = point - segment.origin;
    const SegmentPoint fromEnd = point - (segment.origin + segment.direction);
    if (segment.lengthSquared > 0.0f) {
        const float fraction = segment.direction.Dot(fromStart) / segment.lengthSquared;
        if (fraction > 0.0f && fraction < 1.0f) {
            const SegmentPoint nearest = segment.origin + segment.direction * fraction;
            const float distance = (nearest - point).Length();
            return ((fromEnd.Length() + distance) * (1.0f - fraction) +
                    (fromStart.Length() + distance) * fraction) * 0.5f;
        }
        const SegmentPoint midpoint = segment.origin + segment.direction * 0.5f;
        return (fromStart.Length() + 2.0f * (point - midpoint).Length() +
                fromEnd.Length()) * 0.25f;
    }
    return fromStart.Length();
}
}   // namespace f4m_1408c72a0

// @f4 0x1408c76a0
// CombatMathUtilities::CalculateIntersection   combatmathutilities.cpp:950
namespace f4m_1408c76b0 {
// src: PC_PDB_2019 0x1408c76b0

namespace CombatMathUtilities {

template <class T>
class ShapeT {
public:
    unsigned char ucType;
    unsigned char ucFlags;
    unsigned short usUnknown02;
};

class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Direction;
    float fLengthSquared;
};

class Line : public LineSegment {
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

bool CalculateIntersection(const Line& arLine, const Sphere& arSphere, float& arfIntersection1, float& arfIntersection2)
{
    float fDX = arSphere.Center.x - arLine.Start.x;
    float fDY = arSphere.Center.y - arLine.Start.y;
    float fDZ = arSphere.Center.z - arLine.Start.z;
    float fB = fDX * arLine.Direction.x + fDY * arLine.Direction.y + fDZ * arLine.Direction.z;
    float fC = (fDX * fDX + fDY * fDY + fDZ * fDZ - arSphere.fRadius * arSphere.fRadius) * arLine.fLengthSquared;
    float fDisc = fB * fB - fC;
    if (fDisc >= 0.0f) {
        float fRoot = sqrtf(fDisc);
        fRoot = fRoot > 0.0001f ? fRoot : 0.0001f;
        float fInv = 1.0f / arLine.fLengthSquared;
        float fT1 = (fB - fRoot) * fInv;
        arfIntersection1 = fT1 > -FLT_MAX ? fT1 : -FLT_MAX;
        float fT2 = (fRoot + fB) * fInv;
        arfIntersection2 = fT2 < FLT_MAX ? fT2 : FLT_MAX;
        return true;
    }
    return false;
}

}
}   // namespace f4m_1408c76b0

// @f4 0x1408c7780
// CombatMathUtilities::CalculateIntersection   combatmathutilities.cpp:979
namespace f4m_1408c7790 {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    float operator*(const NiPoint3& arPoint) const { return x * arPoint.x + y * arPoint.y + z * arPoint.z; }
};

namespace CombatMathUtilities
{
    template <class T> class ShapeT {
    public:
        uint32_t uiUnknown00;  // meaning unknown
    };

    class LineSegment {
    public:
        NiPoint3 Start;
        NiPoint3 Vector;
        float fSquaredLength;
    };

    class Sphere : public ShapeT<Sphere> {
    public:
        NiPoint3 Center;
        float fRadius;
    };

    float CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);
    bool CalculateIntersection(const LineSegment& arSegment, const Sphere& arSphere, float& arfIntersection1, float& arfIntersection2);
}

// src: PC_PDB_2019 0x1408c7790
bool CombatMathUtilities::CalculateIntersection(const LineSegment& arSegment, const Sphere& arSphere, float& arfIntersection1, float& arfIntersection2)
{
    arfIntersection1 = -1.0f;
    arfIntersection2 = -1.0f;

    float fRadiusSquared = arSphere.fRadius * arSphere.fRadius;
    bool bIntersects = false;
    if (CalculateDistanceSquared(arSegment, arSphere.Center) <= fRadiusSquared)
    {
        NiPoint3 kToCenter = arSphere.Center - arSegment.Start;
        float fDot = kToCenter * arSegment.Vector;
        float fInvLength = arSegment.fSquaredLength > 0.0f ? 1.0f / arSegment.fSquaredLength : FLT_MAX;

        float fRoot = sqrtf((fDot * fDot * fInvLength - kToCenter * kToCenter + fRadiusSquared) * fInvLength);
        float fMid = fInvLength * fDot;

        float fNear = fMid - fRoot;
        arfIntersection1 = fNear > 0.0f ? fNear : 0.0f;
        float fFar = fMid + fRoot;
        arfIntersection2 = fFar < 1.0f ? fFar : 1.0f;
        bIntersects = true;
    }
    return bIntersects;
}
}   // namespace f4m_1408c7790

// @f4 0x1408c7910
// CombatMathUtilities::CalculateIntersection   combatmathutilities.cpp:1070
namespace f4m_1408c7920 {
struct SlabPoint {
  SlabPoint() {}
  float x, y, z;
  SlabPoint(float x, float y, float z) : x(x), y(y), z(z) {}
  SlabPoint(const SlabPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float dot(const SlabPoint &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  SlabPoint operator-(const SlabPoint &rhs) const {
    return SlabPoint(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  SlabPoint operator-() const { return SlabPoint(-x, -y, -z); }
  float operator[](unsigned axis) const {
    const char *bytes = reinterpret_cast<const char *>(this);
    return *reinterpret_cast<const float *>(bytes + axis * sizeof(float));
  }
};

static_assert(sizeof(SlabPoint) == 3 * sizeof(float),
              "Point coordinates must be contiguous");

struct SlabSegment {
  SlabPoint origin, direction;
  float lengthSquared;
  SlabSegment(const SlabPoint &p, const SlabPoint &d, float len)
      : origin(p), direction(d), lengthSquared(len) {}
};

struct SlabBoxAxis {
  SlabPoint vector;
  float w;
};

struct OrientedSlabBox {
  SlabBoxAxis frameOrigin, axes[3];
  SlabPoint center, extents;

  SlabPoint project(const SlabPoint &point) const {
    SlabPoint result;
    result.x = axes[0].vector.dot(point);
    result.y = axes[1].vector.dot(point);
    result.z = axes[2].vector.dot(point);
    return result;
  }
};

extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
struct SlabBounds {
  unsigned short flags;
  unsigned char layer, group;
  SlabPoint minimum, maximum;
  SlabBounds(const SlabPoint &low, const SlabPoint &high)
      : flags(0), layer(CombatMathUtilities_ShapeT_uiShapeType), group(0), minimum(low), maximum(high) {}
};

// src: reasoned from line clipping against three oriented box axes
bool ClipLineToOrientedBox(const SlabSegment &segment,
                              const OrientedSlabBox &box, float &enter,
                              float &leave) {
  const SlabSegment local(box.project(segment.origin - box.center),
                          box.project(segment.direction),
                          segment.lengthSquared);
  const SlabBounds bounds(-box.extents, box.extents);
  enter = -FLT_MAX;
  leave = FLT_MAX;
  bool hit = true;
  for (unsigned axis = 0; axis < 3 && hit; ++axis) {
    if (local.direction[axis] != 0.0f) {
      const float inv = 1.0f / local.direction[axis];
      const float a = (bounds.minimum[axis] - local.origin[axis]) * inv;
      const float b = (bounds.maximum[axis] - local.origin[axis]) * inv;
      const float nearHit = a < b ? a : b;
      enter = enter > nearHit ? enter : nearHit;
      const float farHit = a > b ? a : b;
      leave = leave < farHit ? leave : farHit;
      hit = leave >= enter;
    } else if (local.origin[axis] < bounds.minimum[axis] ||
               local.origin[axis] > bounds.maximum[axis]) {
      hit = false;
    }
  }
  return hit;
}
}   // namespace f4m_1408c7920

// @f4 0x1408c7c00
// CombatMathUtilities::CalculateIntersection   combatmathutilities.cpp:1083
namespace f4m_1408c7c10 {
struct SlabPoint {
  SlabPoint() {}
  float x, y, z;
  SlabPoint(float x, float y, float z) : x(x), y(y), z(z) {}
  SlabPoint(const SlabPoint &p) : x(p.x), y(p.y), z(p.z) {}
  float dot(const SlabPoint &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  SlabPoint operator-(const SlabPoint &rhs) const {
    return SlabPoint(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  SlabPoint operator-() const { return SlabPoint(-x, -y, -z); }
  float operator[](unsigned axis) const {
    const char *bytes = reinterpret_cast<const char *>(this);
    return *reinterpret_cast<const float *>(bytes + axis * sizeof(float));
  }
};

static_assert(sizeof(SlabPoint) == 3 * sizeof(float),
              "Point coordinates must be contiguous");

struct SlabSegment {
  SlabPoint origin, direction;
  float lengthSquared;
  SlabSegment(const SlabPoint &p, const SlabPoint &d, float len)
      : origin(p), direction(d), lengthSquared(len) {}
};

struct SlabBoxAxis {
  SlabPoint vector;
  float w;
};

struct OrientedSlabBox {
  SlabBoxAxis frameOrigin, axes[3];
  SlabPoint center, extents;

  SlabPoint project(const SlabPoint &point) const {
    SlabPoint result;
    result.x = axes[0].vector.dot(point);
    result.y = axes[1].vector.dot(point);
    result.z = axes[2].vector.dot(point);
    return result;
  }
};

extern unsigned char CombatMathUtilities_ShapeT_uiShapeType;
struct SlabBounds {
  unsigned short flags;
  unsigned char layer, group;
  SlabPoint minimum, maximum;
  SlabBounds(const SlabPoint &low, const SlabPoint &high)
      : flags(0), layer(CombatMathUtilities_ShapeT_uiShapeType), group(0), minimum(low), maximum(high) {}
};

// src: reasoned from segment clipping against three oriented box axes
bool ClipSegmentToOrientedBox(const SlabSegment &segment,
                              const OrientedSlabBox &box, float &enter,
                              float &leave) {
  const SlabSegment local(box.project(segment.origin - box.center),
                          box.project(segment.direction),
                          segment.lengthSquared);
  const SlabBounds bounds(-box.extents, box.extents);
  enter = 0.0f;
  leave = 1.0f;
  bool hit = true;
  for (unsigned axis = 0; axis < 3 && hit; ++axis) {
    if (local.direction[axis] != 0.0f) {
      const float inv = 1.0f / local.direction[axis];
      const float a = (bounds.minimum[axis] - local.origin[axis]) * inv;
      const float b = (bounds.maximum[axis] - local.origin[axis]) * inv;
      const float nearHit = a < b ? a : b;
      enter = enter > nearHit ? enter : nearHit;
      const float farHit = a > b ? a : b;
      leave = leave < farHit ? leave : farHit;
      hit = leave >= enter;
    } else if (local.origin[axis] < bounds.minimum[axis] ||
               local.origin[axis] > bounds.maximum[axis]) {
      hit = false;
    }
  }
  return hit;
}
}   // namespace f4m_1408c7c10

// @f4 0x1408c7ef0
// CombatMathUtilities::CalculateIntersection   combatmathutilities.cpp:1096
namespace f4m_1408c7f00 {
class NiPoint3
{
public:
    float x;
    float y;
    float z;
    float Dot(const NiPoint3& b) const { return x * b.x + y * b.y + z * b.z; }
};

class CombatMathUtilities
{
public:
    class LineSegment
    {
    public:
        NiPoint3 m_Point;
        NiPoint3 m_Direction;
    };

    class Line : public LineSegment
    {
    };

    class HalfSpace
    {
    public:
        unsigned int m_Type;
        NiPoint3 m_Plane;
        float m_Distance;
    };

    static bool CalculateIntersection(Line const& arLine, HalfSpace const& arHalfSpace, float& arfIntersection1, float& arfIntersection2);
};

// src: PC_PDB_2019 0x1408c7f00
bool CombatMathUtilities::CalculateIntersection(Line const& arLine, HalfSpace const& arHalfSpace, float& arfIntersection1, float& arfIntersection2)
{
    float numer = arHalfSpace.m_Plane.Dot(arLine.m_Point);
    float denom = arHalfSpace.m_Plane.Dot(arLine.m_Direction);

    if (denom == 0.0f && numer > arHalfSpace.m_Distance)
        return false;

    float t1;
    if (denom >= 0.0f)
        t1 = -3.402823466e+38f;
    else
        t1 = (arHalfSpace.m_Distance - numer) / denom;
    arfIntersection1 = t1;

    float t2;
    if (denom <= 0.0f)
        t2 = 3.402823466e+38f;
    else
        t2 = (arHalfSpace.m_Distance - numer) / denom;
    arfIntersection2 = t2;
    return true;
}
}   // namespace f4m_1408c7f00

// @f4 0x1408c7fa0
// CombatMathUtilities::CalculateIntersection   combatmathutilities.cpp:1121
namespace f4m_1408c7fb0 {
extern float DAT_142c4b1f4;
extern float DAT_142c48d68;
extern float DAT_142c48d60;

// src: PC_PDB_2019 0x1408c7fb0
namespace CombatMathUtilities
{
class LineSegment
{
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

class HalfSpace
{
public:
    int eShapeType;
    NiPoint3 Normal;
    float Distance;
    NiPoint3 Point;
};

bool CalculateIntersection(const LineSegment& arSegment, const HalfSpace& arHalfSpace,
                           float& arfIntersection1, float& arfIntersection2)
{
    float nx = arHalfSpace.Normal.x;
    float ny = arHalfSpace.Normal.y;
    float nz = arHalfSpace.Normal.z;
    float fStartDot = ny * arSegment.Start.y + nx * arSegment.Start.x + nz * arSegment.Start.z;
    float fDot = ny * arSegment.Vector.y + nx * arSegment.Vector.x + nz * arSegment.Vector.z;

    if (fDot == 0.0f && fStartDot > arHalfSpace.Distance)
        return false;

    {
        float fParam1 = fDot >= 0.0f ? DAT_142c4b1f4 : (arHalfSpace.Distance - fStartDot) / fDot;
        float fParam2 = fDot <= 0.0f ? DAT_142c48d68 : (arHalfSpace.Distance - fStartDot) / fDot;
        float fMaxT = DAT_142c48d60;

        if (fParam1 > fMaxT || fParam2 < 0.0f)
            return false;

        if (fParam1 <= 0.0f)
            fParam1 = 0.0f;
        arfIntersection1 = fParam1;
        if (fParam2 >= fMaxT)
            fParam2 = fMaxT;
        arfIntersection2 = fParam2;
        return true;
    }
}
}
}   // namespace f4m_1408c7fb0

// @f4 0x1408c82b0
// CombatMathUtilities::Calculate2DIntersection   combatmathutilities.cpp:1206
namespace f4m_1408c82c0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
    float SqrLength() const { return x * x + y * y + z * z; }
    float Dot2D(const NiPoint3& o) const { return x * o.x + y * o.y; }
    float SqrLength2D() const { return x * x + y * y; }
};
namespace CombatMathUtilities {
class LineSegment { public: NiPoint3 Start; NiPoint3 Vector; float fSquaredLength; };
template <typename T> class ShapeT { public: uint32_t eShapeType; };
class Sphere : public ShapeT<Sphere> { public: NiPoint3 Center; float fRadius; };
float CalculateXYDistanceSquared(LineSegment const& arSegment, NiPoint3 const& arPoint);
// src: PC_PDB_2019 0x1408c82c0
bool Calculate2DIntersection(LineSegment const& arSegment, Sphere const& arSphere, float& arfIntersection1, float& arfIntersection2) {
    arfIntersection1 = -1.0f;
    arfIntersection2 = -1.0f;
    float fRadiusSq = arSphere.fRadius * arSphere.fRadius;
    const NiPoint3& rCenter = arSphere.Center;
    if (CalculateXYDistanceSquared(arSegment, rCenter) <= fRadiusSq) {
        NiPoint3 kDiff = rCenter - arSegment.Start;
        float fB = arSegment.Vector.Dot2D(kDiff);
        float fA = arSegment.Vector.SqrLength2D();
        float fInvA = (fA > 0.0f) ? (1.0f / fA) : FLT_MAX;
        float fDisc = (fB * fB * fInvA - kDiff.SqrLength2D() + fRadiusSq) * fInvA;
        float fRoot = std::sqrt(fDisc);
        float fMid = fB * fInvA;
        float fT1 = fMid - fRoot;
        if (fT1 <= 0.0f) fT1 = 0.0f;
        arfIntersection1 = fT1;
        float fT2 = fMid + fRoot;
        if (fT2 >= 1.0f) fT2 = 1.0f;
        arfIntersection2 = fT2;
        return true;
    }
    return false;
}
}
}   // namespace f4m_1408c82c0

// @f4 0x1408c83f0
// CombatMathUtilities::Calculate2DIntersection   combatmathutilities.cpp:1238
namespace f4m_1408c8400 {
namespace CombatMathUtilities
{
class LineSegment
{
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

// src: PC_PDB_2019 0x1408c8400
bool Calculate2DIntersection(const LineSegment& arSegment1, const LineSegment& arSegment2, float& arfIntersection)
{
    arfIntersection = -1.0f;
    float cross = arSegment2.Vector.y * arSegment1.Vector.x - arSegment2.Vector.x * arSegment1.Vector.y;
    if (fabsf(cross) > 0.0001f)
    {
        float dx = arSegment2.Start.x - arSegment1.Start.x;
        float dy = arSegment2.Start.y - arSegment1.Start.y;
        float invCross = 1.0f / cross;
        float t1 = (arSegment2.Vector.y * dx - arSegment2.Vector.x * dy) * invCross;
        float t2 = (arSegment1.Vector.y * dx - arSegment1.Vector.x * dy) * invCross;
        if (t1 >= 0.0f && t2 >= 0.0f && t1 <= 1.0f && t2 <= 1.0f)
        {
            arfIntersection = t1;
            return true;
        }
    }
    return false;
}
}
}   // namespace f4m_1408c8400

// @f4 0x1408c8b40
// CombatMathUtilities::CreateCapsule   combatmathutilities.cpp:1365
namespace f4m_1408c8b50 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    float x;
    float y;
    float z;
};

enum ACTOR_LOS_LOCATION {
    LOS_LOCATION_EYE = 0,
    LOS_LOCATION_TORSO = 1,
    LOS_LOCATION_HEAD = 2
};

class ActorState {
public:
    virtual ~ActorState();
    uint32_t uiFlags1;            // +0x8
    uint32_t unk0c_0 : 11;        // +0xc
    uint32_t eWeaponState : 3;
    uint32_t eSitSleepState : 4;
    uint32_t unk0c_18 : 14;
};

struct OBJ_REFR {
    NiPoint3 angle;     // +0x0
    float unk0c;
    NiPoint3 location;  // +0x10
    float unk1c;
};

// Stand-in for the TESObjectREFR/Actor parts this function reads.
class Actor {
public:
    virtual void Unk_000(); virtual void Unk_001(); virtual void Unk_002(); virtual void Unk_003(); virtual void Unk_004(); virtual void Unk_005();
    virtual void Unk_006(); virtual void Unk_007(); virtual void Unk_008(); virtual void Unk_009(); virtual void Unk_00A(); virtual void Unk_00B();
    virtual void Unk_00C(); virtual void Unk_00D(); virtual void Unk_00E(); virtual void Unk_00F(); virtual void Unk_010(); virtual void Unk_011();
    virtual void Unk_012(); virtual void Unk_013(); virtual void Unk_014(); virtual void Unk_015(); virtual void Unk_016(); virtual void Unk_017();
    virtual void Unk_018(); virtual void Unk_019(); virtual void Unk_01A(); virtual void Unk_01B(); virtual void Unk_01C(); virtual void Unk_01D();
    virtual void Unk_01E(); virtual void Unk_01F(); virtual void Unk_020(); virtual void Unk_021(); virtual void Unk_022(); virtual void Unk_023();
    virtual void Unk_024(); virtual void Unk_025(); virtual void Unk_026(); virtual void Unk_027(); virtual void Unk_028(); virtual void Unk_029();
    virtual void Unk_02A(); virtual void Unk_02B(); virtual void Unk_02C(); virtual void Unk_02D(); virtual void Unk_02E(); virtual void Unk_02F();
    virtual void Unk_030(); virtual void Unk_031(); virtual void Unk_032(); virtual void Unk_033(); virtual void Unk_034(); virtual void Unk_035();
    virtual void Unk_036(); virtual void Unk_037(); virtual void Unk_038(); virtual void Unk_039(); virtual void Unk_03A(); virtual void Unk_03B();
    virtual void Unk_03C(); virtual void Unk_03D(); virtual void Unk_03E(); virtual void Unk_03F(); virtual void Unk_040(); virtual void Unk_041();
    virtual void Unk_042(); virtual void Unk_043(); virtual void Unk_044(); virtual void Unk_045(); virtual void Unk_046(); virtual void Unk_047();
    virtual void Unk_048(); virtual void Unk_049(); virtual void Unk_04A(); virtual void Unk_04B(); virtual void Unk_04C(); virtual void Unk_04D();
    virtual void Unk_04E(); virtual void Unk_04F(); virtual void Unk_050(); virtual void Unk_051(); virtual void Unk_052(); virtual void Unk_053();
    virtual void Unk_054(); virtual void Unk_055(); virtual void Unk_056(); virtual void Unk_057(); virtual void Unk_058(); virtual void Unk_059();
    virtual void Unk_05A(); virtual void Unk_05B(); virtual void Unk_05C(); virtual void Unk_05D(); virtual void Unk_05E(); virtual void Unk_05F();
    virtual void Unk_060(); virtual void Unk_061(); virtual void Unk_062(); virtual void Unk_063(); virtual void Unk_064(); virtual void Unk_065();
    virtual void Unk_066(); virtual void Unk_067(); virtual void Unk_068(); virtual void Unk_069(); virtual void Unk_06A(); virtual void Unk_06B();
    virtual void Unk_06C(); virtual void Unk_06D(); virtual void Unk_06E(); virtual void Unk_06F(); virtual void Unk_070(); virtual void Unk_071();
    virtual void Unk_072(); virtual void Unk_073(); virtual void Unk_074(); virtual void Unk_075(); virtual void Unk_076(); virtual void Unk_077();
    virtual void Unk_078(); virtual void Unk_079(); virtual void Unk_07A(); virtual void Unk_07B(); virtual void Unk_07C(); virtual void Unk_07D();
    virtual void Unk_07E(); virtual void Unk_07F(); virtual void Unk_080(); virtual void Unk_081(); virtual void Unk_082(); virtual void Unk_083();
    virtual void Unk_084(); virtual void Unk_085(); virtual void Unk_086(); virtual void Unk_087(); virtual void Unk_088(); virtual void Unk_089();
    virtual void Unk_08A(); virtual void Unk_08B(); virtual void Unk_08C(); virtual void Unk_08D(); virtual void Unk_08E(); virtual void Unk_08F();
    virtual void Unk_090(); virtual void Unk_091(); virtual void Unk_092(); virtual void Unk_093(); virtual void Unk_094(); virtual void Unk_095();
    virtual void Unk_096(); virtual void Unk_097(); virtual void Unk_098(); virtual void Unk_099(); virtual void Unk_09A(); virtual void Unk_09B();
    virtual void Unk_09C(); virtual void Unk_09D(); virtual void Unk_09E(); virtual void Unk_09F(); virtual void Unk_0A0(); virtual void Unk_0A1();
    virtual void Unk_0A2(); virtual void Unk_0A3(); virtual void Unk_0A4(); virtual void Unk_0A5(); virtual void Unk_0A6(); virtual void Unk_0A7();
    virtual void Unk_0A8(); virtual void Unk_0A9(); virtual void Unk_0AA(); virtual void Unk_0AB(); virtual void Unk_0AC(); virtual void Unk_0AD();
    virtual void Unk_0AE(); virtual void Unk_0AF(); virtual void Unk_0B0(); virtual void Unk_0B1(); virtual void Unk_0B2(); virtual void Unk_0B3();
    virtual void Unk_0B4(); virtual void Unk_0B5(); virtual void Unk_0B6(); virtual void Unk_0B7(); virtual void Unk_0B8(); virtual void Unk_0B9();
    virtual void Unk_0BA(); virtual void Unk_0BB(); virtual void Unk_0BC(); virtual void Unk_0BD(); virtual void Unk_0BE(); virtual void Unk_0BF();
    virtual void Unk_0C0(); virtual void Unk_0C1(); virtual void Unk_0C2(); virtual void Unk_0C3(); virtual void Unk_0C4(); virtual void Unk_0C5();
    virtual void Unk_0C6(); virtual void Unk_0C7(); virtual void Unk_0C8(); virtual void Unk_0C9(); virtual void Unk_0CA(); virtual void Unk_0CB();
    virtual void Unk_0CC(); virtual void Unk_0CD(); virtual void Unk_0CE(); virtual void Unk_0CF(); virtual void Unk_0D0(); virtual void Unk_0D1();
    virtual void Unk_0D2(); virtual void Unk_0D3(); virtual void Unk_0D4(); virtual void Unk_0D5(); virtual void Unk_0D6(); virtual void Unk_0D7();
    virtual void Unk_0D8(); virtual void Unk_0D9(); virtual void Unk_0DA(); virtual void Unk_0DB(); virtual void Unk_0DC(); virtual void Unk_0DD();
    virtual void Unk_0DE(); virtual void Unk_0DF(); virtual void Unk_0E0(); virtual void Unk_0E1(); virtual void Unk_0E2(); virtual void Unk_0E3();
    virtual void Unk_0E4(); virtual void Unk_0E5(); virtual void Unk_0E6(); virtual void Unk_0E7(); virtual void Unk_0E8(); virtual void Unk_0E9();
    virtual void Unk_0EA(); virtual void Unk_0EB(); virtual void Unk_0EC(); virtual void Unk_0ED(); virtual void Unk_0EE(); virtual void Unk_0EF();
    virtual void Unk_0F0(); virtual void Unk_0F1(); virtual void Unk_0F2(); virtual void Unk_0F3(); virtual void Unk_0F4(); virtual void Unk_0F5();
    virtual void Unk_0F6(); virtual void Unk_0F7(); virtual void Unk_0F8(); virtual void Unk_0F9(); virtual void Unk_0FA(); virtual void Unk_0FB();
    virtual void Unk_0FC(); virtual void Unk_0FD(); virtual void Unk_0FE(); virtual void Unk_0FF(); virtual void Unk_100(); virtual void Unk_101();
    virtual void Unk_102(); virtual void Unk_103(); virtual void Unk_104(); virtual void Unk_105(); virtual void Unk_106(); virtual void Unk_107();
    virtual void Unk_108(); virtual void Unk_109(); virtual void Unk_10A(); virtual void Unk_10B(); virtual void Unk_10C(); virtual void Unk_10D();
    virtual void Unk_10E(); virtual void Unk_10F(); virtual void Unk_110(); virtual void Unk_111(); virtual void Unk_112();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    OBJ_REFR data;              // +0xc0
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    ActorState actorState;      // +0x128
};

namespace CombatMathUtilities {
    class LineSegment {
    public:
        NiPoint3 Start;
        NiPoint3 End;
    };
    class Capsule {
    public:
        uint32_t unk00;
        LineSegment Segment;  // +0x4
        float fRadius;        // +0x20
    };
    void CreateCapsule(Actor* apActor, const NiPoint3& arLocation, Capsule& arCapsule, float afRadiusOffset);
    void CreateCapsule(Actor* apActor, Capsule& arCapsule, float afRadiusOffset);
}

// src: PC_PDB_2019 0x1408c8b50
void CombatMathUtilities::CreateCapsule(Actor* apActor, CombatMathUtilities::Capsule& arCapsule, float afRadiusOffset)
{
    if (apActor->actorState.eWeaponState - 2u <= 3u
        && (apActor->actorState.eSitSleepState == 6 || apActor->actorState.eSitSleepState == 8)
        && apActor->actorState.eWeaponState >= 4) {
        NiPoint3 headLocation = apActor->CalculateLOSLocation(LOS_LOCATION_HEAD);
        float fHeight = headLocation.z - apActor->data.location.z;
        CreateCapsule(apActor, headLocation - NiPoint3(0.0f, 0.0f, fHeight), arCapsule, afRadiusOffset);
    } else {
        CreateCapsule(apActor, apActor->data.location, arCapsule, afRadiusOffset);
    }
}
}   // namespace f4m_1408c8b50

// @f4 0x1408c8c10
// CombatMathUtilities::CreateCapsule   combatmathutilities.cpp:1382
namespace f4m_1408c8c20 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
class Actor;
struct ActorMethods {
  void *methods[199];
  float (*heading)(const Actor *);
};
class Actor {
public:
  ActorMethods *methods;
  float Actor_GetRadius() const;
  float Actor_GetCurrentHeight() const;
  float Actor_GetFloatHeight() const;
  float Actor_GetLooking() const;
};
extern float DAT_143724320;
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;
void CombatUtilities_CalculateHeadingVector(float heading, float looking, NiPoint3 &out);
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_uiShapeType_2), flags(0) {}
};
inline float ClampRadius(float r) { return r > 0.0001f ? r : 0.0001f; }
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment &operator=(const Segment &s) {
    start = s.start;
    direction = s.direction;
    lengthSquared = s.lengthSquared;
    return *this;
  }
  Segment(const NiPoint3 &from, const NiPoint3 &to) {
    start = from;
    direction = to - from;
    lengthSquared = direction.LengthSquared();
  }
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const NiPoint3 &from, const NiPoint3 &to, float r)
      : axis(from, to), radius(r) {}
};
// src: PC_PDB_2019 0x1408c8c20
void CreateCapsule(Actor *apActor, const NiPoint3 &arLocation,
                   Capsule &arCapsule, float afRadiusOffset) {
  float radius = apActor->Actor_GetRadius();
  float height = apActor->Actor_GetCurrentHeight();
  float lift = apActor->Actor_GetFloatHeight() > 0.0f ? DAT_143724320 : 0.0f;
  if (!(radius * 2.0f > height + lift)) {
    NiPoint3 from = arLocation + NiPoint3(0, 0, radius - lift);
    NiPoint3 to = arLocation + NiPoint3(0, 0, height - radius);
    arCapsule = Capsule(from, to, ClampRadius(radius + afRadiusOffset));
  } else {
    float half = (height + lift) * 0.5f;
    NiPoint3 center(arLocation.x, arLocation.y, arLocation.z + half);
    NiPoint3 headingVector;
    CombatUtilities_CalculateHeadingVector(apActor->methods->heading(apActor), apActor->Actor_GetLooking(),
                  headingVector);
    headingVector *= radius - half;
    arCapsule = Capsule(center - headingVector, center + headingVector,
                        ClampRadius(half + afRadiusOffset));
  }
}
} // namespace CombatMathUtilities
}   // namespace f4m_1408c8c20

// @f4 0x1408c9740
// CombatMathUtilities::CreateBoundingBox   combatmathutilities.cpp:1469
namespace f4m_1408c9750 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
  NiPoint3 cross(const NiPoint3 &v) const {
    return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
  }
  NiPoint3 unit() const {
    NiPoint3 n(*this);
    float length = sqrtf(n.dot(n));
    if (length > 1.0e-6f) {
      float inverse = 1.0f / length;
      n.x *= inverse;
      n.y *= inverse;
      n.z *= inverse;
    } else {
      n.x = 0.0f;
      n.y = 0.0f;
      n.z = 0.0f;
    }
    return n;
  }
};

struct ScrapPointStorage {
  void *heap;
  NiPoint3 *data;
  unsigned int capacity;
};
struct ScrapPoints {
  ScrapPointStorage storage;
  BSTArrayBase items;
  unsigned int size() const { return items.size; }
  bool empty() const { return !items.size; }
  struct Iterator {
    const NiPoint3 *p;
    Iterator(const NiPoint3 *address) : p(address) {}
    const NiPoint3 &operator*() const { return *p; }
    Iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const Iterator &other) const { return p != other.p; }
  };
  Iterator begin() const { return empty() ? 0 : storage.data; }
  Iterator end() const { return empty() ? 0 : storage.data + size(); }
};

extern const NiPoint3 NiPoint3_ZERO, NiPoint3_UNIT_Z;
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_3;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
extern void BSUtilities_RotateVector(const NiPoint3 &, float angle, NiPoint3 &result,
                          int axis);
extern void DirectX_XMScalarSinCos(float *sine, float *cosine, float angle);

struct BoxAttributes {
  unsigned short flags;
  unsigned char group, options;
  BoxAttributes() : flags(0), group(CombatMathUtilities_ShapeT_uiShapeType_3), options(0) {}
};

struct BoxAxis {
  float x, y, z, w;
  BoxAxis &operator=(__m128 v) {
    x = v.m128_f32[0];
    y = v.m128_f32[1];
    z = v.m128_f32[2];
    w = v.m128_f32[3];
    return *this;
  }
  BoxAxis &operator=(const BoxAxis &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
  }
};

struct OrientedBox {
  BoxAttributes attributes;
  __declspec(align(16)) BoxAxis axes[3];
  NiPoint3 center, extent;

  void setRotation(float angle) {
    float sine, cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, angle);
    __m128 right = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    axes[0] = right;
    axes[1] = _mm_mul_ps(_mm_shuffle_ps(right, right, 0xe1), DirectX_g_XMNegateX);
    axes[2] = DirectX_g_XMIdentityR2;
  }
};

void CombatMathUtilities_CreateBoundingBox(const ScrapPoints &points, float angle,
                   const NiPoint3 &padding, OrientedBox &result) {
  NiPoint3 center = NiPoint3_ZERO;
  for (const NiPoint3 &point : points)
    center += point;
  center = center * (1.0f / points.items.size);

  NiPoint3 minimum = NiPoint3_ZERO, maximum = NiPoint3_ZERO;
  const NiPoint3 forward(sinf(angle), cosf(angle), 0.0f);
  const NiPoint3 right = forward.cross(NiPoint3_UNIT_Z).unit();
  for (const NiPoint3 &point : points) {
    const NiPoint3 offset = point - center;
    NiPoint3 local;
    local.x = offset.dot(right);
    local.y = offset.dot(forward);
    local.z = offset.z;
    minimum = NiPoint3(minimum.x < local.x ? minimum.x : local.x,
                       minimum.y < local.y ? minimum.y : local.y,
                       minimum.z < local.z ? minimum.z : local.z);
    maximum = NiPoint3(maximum.x > local.x ? maximum.x : local.x,
                       maximum.y > local.y ? maximum.y : local.y,
                       maximum.z > local.z ? maximum.z : local.z);
  }
  const NiPoint3 hi = maximum + padding;
  NiPoint3 lo = minimum;
  lo -= padding;
  OrientedBox box;
  const NiPoint3 span = hi - lo;
  box.extent.x = span.x * 0.5f;
  box.extent.y = span.y * 0.5f;
  box.extent.z = span.z * 0.5f;
  BSUtilities_RotateVector((lo + hi) * 0.5f, -angle, box.center, 2);
  const NiPoint3 worldCenter = box.center + center;
  box.setRotation(-angle);
  box.center = worldCenter;
  result = box;
}
}   // namespace f4m_1408c9750

// @f4 0x1408cb6c0
// CombatMathUtilities::CalculateIntersectionInternal   combatmathutilities.cpp:1011
namespace f4m_1408cb6d0 {
struct Ray
{
    float origin[3];
    float direction[3];
};

struct Bounds
{
    uint32_t flags;
    float minimum[3];
    float maximum[3];
};

bool CombatMathUtilities_CalculateIntersectionInternal(const Ray* ray, const Bounds* bounds, float* nearDistance, float* farDistance)
{
    bool intersects = true;
    for (uint32_t axis = 0; axis < 3; ++axis)
    {
        if (!intersects)
            break;

        const float direction = ray->direction[axis];
        if (direction != 0.0f)
        {
            const float inverse = 1.0f / direction;
            const float first = (bounds->minimum[axis] - ray->origin[axis]) * inverse;
            const float second = (bounds->maximum[axis] - ray->origin[axis]) * inverse;
            const float entry = first < second ? first : second;
            *nearDistance = *nearDistance > entry ? *nearDistance : entry;
            const float exit = first > second ? first : second;
            *farDistance = !(*farDistance >= exit) ? *farDistance : exit;
            intersects = *farDistance >= *nearDistance;
        }
        else if (ray->origin[axis] < bounds->minimum[axis] || ray->origin[axis] > bounds->maximum[axis])
            intersects = false;
    }
    return intersects;
}
}   // namespace f4m_1408cb6d0

// @f4 0x140910660
// CombatMathUtilities::CalculateDistance<CombatMathUtilities::Capsule,CombatMathUtilities::Box>   combatmathutilities.cpp:1935
namespace f4m_140910670 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float Length() const {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    return sqrtf(sum);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      *this *= inverse;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};

extern const float DAT_142c4caf0;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
class Box;
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const {
      const NiPoint3 &base = Start();
      return direction + base;
    }
  } segment;
  float radius;
};
NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &);
NiPoint3 CalculateSupport(const Box &, const NiPoint3 &);
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140910670
float CalculateDistance(const Capsule &arShape1, const Box &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  NiPoint3 currentPoint;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    currentPoint.x = -NiPoint3_UNIT_X.x;
    currentPoint.y = -NiPoint3_UNIT_X.y;
    currentPoint.z = -NiPoint3_UNIT_X.z;
    NiPoint3 second = CalculateSupport(arShape2, currentPoint);
    simplex.push_back(first - second);
  }
  enum Result : signed char { Searching = -1, Separated, Intersecting };
  Result result = Searching;
  const NiPoint3 &initial = simplex.back();
  float x = initial.x;
  float y = initial.y;
  float z = initial.z;
  currentPoint.x = x;
  currentPoint.y = y;
  currentPoint.z = z;
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == Searching && iteration < 20;
       ++iteration) {
    NiPoint3 previous;
    previous.x = x;
    previous.y = y;
    previous.z = z;
    NiPoint3 dir = -previous;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.push_back(point - opposite);
    distance = previous.Length();
    const float projection = previous.dot(simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance < 0.01 ||
        previous.Length() < minimum + previous.Length() * DAT_142c4caf0)
      result = Separated;
    else {
      const bool containsOrigin = UpdateClosestPoint(simplex, currentPoint);
      z = currentPoint.z;
      y = currentPoint.y;
      x = currentPoint.x;
      if (containsOrigin)
        result = Intersecting;
    }
  }
  if (!(result < Intersecting && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_140910670

// @f4 0x140910b60
// CombatMathUtilities::CalculateDistance<CombatMathUtilities::Capsule,CombatMathUtilities::Cone>   combatmathutilities.cpp:1935
namespace f4m_140910b70 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float Length() const {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    return sqrtf(sum);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      *this *= inverse;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};

extern const float DAT_142c4caf0;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
class Cone;
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const {
      const NiPoint3 &base = Start();
      return direction + base;
    }
  } segment;
  float radius;
};
NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &);
NiPoint3 CalculateSupport(const Cone &, const NiPoint3 &);
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140910b70
float CalculateDistance(const Capsule &arShape1, const Cone &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  NiPoint3 currentPoint;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    currentPoint.x = -NiPoint3_UNIT_X.x;
    currentPoint.y = -NiPoint3_UNIT_X.y;
    currentPoint.z = -NiPoint3_UNIT_X.z;
    NiPoint3 second = CalculateSupport(arShape2, currentPoint);
    simplex.push_back(first - second);
  }
  enum Result : signed char { Searching = -1, Separated, Intersecting };
  Result result = Searching;
  const NiPoint3 &initial = simplex.back();
  float x = initial.x;
  float y = initial.y;
  float z = initial.z;
  currentPoint.x = x;
  currentPoint.y = y;
  currentPoint.z = z;
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == Searching && iteration < 20;
       ++iteration) {
    NiPoint3 previous;
    previous.x = x;
    previous.y = y;
    previous.z = z;
    NiPoint3 dir = -previous;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.push_back(point - opposite);
    distance = previous.Length();
    const float projection = previous.dot(simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance < 0.01 ||
        previous.Length() < minimum + previous.Length() * DAT_142c4caf0)
      result = Separated;
    else {
      const bool containsOrigin = UpdateClosestPoint(simplex, currentPoint);
      z = currentPoint.z;
      y = currentPoint.y;
      x = currentPoint.x;
      if (containsOrigin)
        result = Intersecting;
    }
  }
  if (!(result < Intersecting && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_140910b70

// @f4 0x140911060
// CombatMathUtilities::CalculateDistance<CombatMathUtilities::Capsule,CombatMathUtilities::HalfSpace>   combatmathutilities.cpp:1935
namespace f4m_140911070 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float Length() const {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    return sqrtf(sum);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      *this *= inverse;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};

extern const float DAT_142c4caf0;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {DAT_142c5bf48, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = DAT_142c496c8;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
class HalfSpace;
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const {
      const NiPoint3 &base = Start();
      return direction + base;
    }
  } segment;
  float radius;
};
NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &);
NiPoint3 CalculateSupport(const HalfSpace &, const NiPoint3 &);
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &, NiPoint3 &);

static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140911070
float CalculateDistance(const Capsule &arShape1, const HalfSpace &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  NiPoint3 currentPoint;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    currentPoint.x = -NiPoint3_UNIT_X.x;
    currentPoint.y = -NiPoint3_UNIT_X.y;
    currentPoint.z = -NiPoint3_UNIT_X.z;
    NiPoint3 second = CalculateSupport(arShape2, currentPoint);
    simplex.push_back(first - second);
  }
  enum Result : signed char { Searching = -1, Separated, Intersecting };
  Result result = Searching;
  const NiPoint3 &initial = simplex.back();
  float x = initial.x;
  float y = initial.y;
  float z = initial.z;
  currentPoint.x = x;
  currentPoint.y = y;
  currentPoint.z = z;
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == Searching && iteration < 20;
       ++iteration) {
    NiPoint3 previous;
    previous.x = x;
    previous.y = y;
    previous.z = z;
    NiPoint3 dir = -previous;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.push_back(point - opposite);
    distance = previous.Length();
    const float projection = previous.dot(simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance < 0.01 ||
        previous.Length() < minimum + previous.Length() * DAT_142c4caf0)
      result = Separated;
    else {
      const bool containsOrigin = UpdateClosestPoint(simplex, currentPoint);
      z = currentPoint.z;
      y = currentPoint.y;
      x = currentPoint.x;
      if (containsOrigin)
        result = Intersecting;
    }
  }
  if (!(result < Intersecting && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace f4m_140911070

// @f4 0x14092a5f0
// CombatMathUtilities::CalculateSupport<CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> >,CombatMathUtilities::SweptShape<CombatMathUtilities::SweptShape<Com   combatmathutilities.cpp:1625
namespace f4m_14092a600 {
namespace RoundedPatchPair {

struct SupportPoint {
  float x, y, z;
  SupportPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  SupportPoint(const SupportPoint &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const SupportPoint &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  SupportPoint operator*(float scale) const {
    return SupportPoint(x * scale, y * scale, z * scale);
  }
  SupportPoint operator+(const SupportPoint &rhs) const {
    return SupportPoint(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  SupportPoint operator-(const SupportPoint &rhs) const {
    return SupportPoint(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  SupportPoint operator-() const {
    return SupportPoint(-x, -y, -z);
  }
  SupportPoint &operator+=(const SupportPoint &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
  SupportPoint normalized() const {
    SupportPoint unit(*this);
    float length = sqrtf(unit.dot(unit));
    if (length > 0.000001f) {
      float inverse = 1.0f / length;
      unit.x *= inverse;
      unit.y *= inverse;
      unit.z *= inverse;
    } else {
      unit.x = 0.0f;
      unit.y = 0.0f;
      unit.z = 0.0f;
    }
    return unit;
  }
};

SupportPoint operator*(const float &scale, const SupportPoint &point) {
  return SupportPoint(scale * point.x, scale * point.y, scale * point.z);
}

struct RoundedPatch {
  SupportPoint normal, origin;
  float radius;
  SupportPoint edges[2];
};

SupportPoint CombatMathUtilities_CalculateSupport_12(const RoundedPatch &rounded, const RoundedPatch &other,
                           const SupportPoint &direction) {
  SupportPoint first = rounded.origin + rounded.radius * direction.normalized();
  if (rounded.edges[0].dot(direction) > 0.0f)
    first += rounded.edges[0];
  if (rounded.edges[1].dot(direction) > 0.0f)
    first += rounded.edges[1];
  const SupportPoint opposite = -direction;
  SupportPoint second = other.origin + opposite.normalized() * other.radius;
  if (other.edges[0].dot(opposite) > 0.0f)
    second += other.edges[0];
  if (other.edges[1].dot(opposite) > 0.0f)
    second += other.edges[1];
  return first - second;
}
}
}   // namespace f4m_14092a600

// @f4 0x14096cd30
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::AABB,CombatMathUtilities::Capsule>   combatmathutilities.cpp:1848
namespace f4m_14096cd40 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class AABB {
public:
  unsigned shapeType;
  NiPoint3 minimum, maximum;
  NiPoint3 Support(const NiPoint3 &dir) const {
    return NiPoint3(dir.x > 0 ? maximum.x : minimum.x,
                    dir.y > 0 ? maximum.y : minimum.y,
                    dir.z > 0 ? maximum.z : minimum.z);
  }
};
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

template <class A, class B>
NiPoint3 CalculateSupport(const A &, const B &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14096cd40
bool CheckIntersection<AABB, Capsule>(const AABB &arShape1,
                                      const Capsule &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 boxPoint = arShape1.Support(dir);
    simplex.Push(boxPoint - Support(arShape2, -dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_14096cd40

// @f4 0x1409701f0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Box,CombatMathUtilities::Capsule>   combatmathutilities.cpp:1848
namespace f4m_140970200 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box &box, const NiPoint3 &direction) {
  NiPoint3 result = box.Center;
  for (int i = 0; i < 3; ++i) {
    const float *row = box.Orientation.m_pEntry[i];
    const NiPoint3 axis(row[0], row[1], row[2]);
    float projection = direction.dot(axis);
    float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
    result += axis * box.HalfExtents.component[i] * sign;
  }
  return result;
}



class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return direction + start; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140970200
bool CheckIntersection<Box, Capsule>(const Box &arShape1,
                                     const Capsule &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = CalculateSupport(arShape1, dir);
    NiPoint3 opposite = Support(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140970200

// @f4 0x1409736a0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::AABB>   combatmathutilities.cpp:1848
namespace f4m_1409736b0 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class AABB {
public:
  unsigned type;
  NiPoint3 minimum, maximum;
};
inline NiPoint3 CalculateSupport(const AABB &box, const NiPoint3 &d) {
  return NiPoint3(d.x > 0 ? box.maximum.x : box.minimum.x,
                  d.y > 0 ? box.maximum.y : box.minimum.y,
                  d.z > 0 ? box.maximum.z : box.minimum.z);
}

class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  float projection = unit.dot(c.segment.direction);
  return (projection > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x1409736b0
bool CheckIntersection<Capsule, AABB>(const Capsule &arShape1,
                                     const AABB &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_1409736b0

// @f4 0x140973b40
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::Box>   combatmathutilities.cpp:1848
namespace f4m_140973b50 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box &box, const NiPoint3 &direction) {
  NiPoint3 result = box.Center;
  for (int i = 0; i < 3; ++i) {
    const float *row = box.Orientation.m_pEntry[i];
    const NiPoint3 axis(row[0], row[1], row[2]);
    float projection = direction.dot(axis);
    float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
    result += axis * box.HalfExtents.component[i] * sign;
  }
  return result;
}

class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140973b50
bool CheckIntersection<Capsule, Box>(const Capsule &arShape1,
                                     const Box &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140973b50

// @f4 0x140973fb0
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::Cone>   combatmathutilities.cpp:1848
namespace f4m_140973fc0 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct LineSegment {
  NiPoint3 Start, Vector;
  float fSquaredLength;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone &cone, const NiPoint3 &direction) {
  NiPoint3 radial =
      cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
  radial.Unitize();
  const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
  const NiPoint3 top =
      radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
  return direction.dot(top - base) < 0.0f ? base : top;
}
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140973fc0
bool CheckIntersection<Capsule, Cone>(const Capsule &arShape1,
                                      const Cone &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140973fc0

// @f4 0x140974420
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Capsule,CombatMathUtilities::HalfSpace>   combatmathutilities.cpp:1848
namespace f4m_140974430 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 UnitCross(const NiPoint3 &pt) const {
    NiPoint3 result = cross(pt);
    result.Unitize();
    return result;
  }

  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct PlaneEquation {
  NiPoint3 Normal;
  float fPosition;
};
class HalfSpace : public Shape {
public:
  PlaneEquation m_Plane;
  NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane,
                                 const NiPoint3 &direction) {
  NiPoint3 d = direction;
  if (d.dot(plane.m_Plane.Normal) < 0.0f) {
    NiPoint3 center = plane.Point;
    center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
    return center;
  } else {
    NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
    NiPoint3 forward = plane.m_Plane.Normal.cross(right);
    forward.Unitize();
    const float rightProjection = d.dot(right);
    right *= DAT_142d0fa00 * (rightProjection > 0.0f   ? 1.0f
                              : rightProjection < 0.0f ? -1.0f
                                                       : 0.0f);
    const float forwardProjection = d.dot(forward);
    forward *= DAT_142d0fa00 * (forwardProjection > 0.0f   ? 1.0f
                                : forwardProjection < 0.0f ? -1.0f
                                                           : 0.0f);
    return plane.Point + right + forward;
  }
}

class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140974430
bool CheckIntersection<Capsule, HalfSpace>(const Capsule &arShape1,
                                           const HalfSpace &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140974430

// @f4 0x140977a20
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::Cone,CombatMathUtilities::Capsule>   combatmathutilities.cpp:1848
namespace f4m_140977a30 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct LineSegment {
  NiPoint3 Start, Vector;
  float fSquaredLength;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone &cone, const NiPoint3 &direction) {
  NiPoint3 radial =
      cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
  radial.Unitize();
  const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
  const NiPoint3 top =
      radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
  return direction.dot(top - base) < 0.0f ? base : top;
}
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140977a30
bool CheckIntersection<Cone, Capsule>(const Cone &arShape1,
                                      const Capsule &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = CalculateSupport(arShape1, dir);
    NiPoint3 opposite = Support(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_140977a30

// @f4 0x14097b310
// CombatMathUtilities::CheckIntersection<CombatMathUtilities::HalfSpace,CombatMathUtilities::Capsule>   combatmathutilities.cpp:1848
namespace f4m_14097b320 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 UnitCross(const NiPoint3 &pt) const {
    NiPoint3 result = cross(pt);
    result.Unitize();
    return result;
  }

  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct PlaneEquation {
  NiPoint3 Normal;
  float fPosition;
};
class HalfSpace : public Shape {
public:
  PlaneEquation m_Plane;
  NiPoint3 Point;
};
extern const float DAT_142d0fa00;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane,
                                 const NiPoint3 &direction) {
  NiPoint3 d = direction;
  if (d.dot(plane.m_Plane.Normal) < 0.0f) {
    NiPoint3 center = plane.Point;
    center += d * (DAT_142d0fa00 / sqrtf(d.dot(d)));
    return center;
  } else {
    NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
    NiPoint3 forward = plane.m_Plane.Normal.cross(right);
    forward.Unitize();
    const float rightProjection = d.dot(right);
    right *= DAT_142d0fa00 * (rightProjection > 0.0f   ? 1.0f
                              : rightProjection < 0.0f ? -1.0f
                                                       : 0.0f);
    const float forwardProjection = d.dot(forward);
    forward *= DAT_142d0fa00 * (forwardProjection > 0.0f   ? 1.0f
                                : forwardProjection < 0.0f ? -1.0f
                                                           : 0.0f);
    return plane.Point + right + forward;
  }
}

class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return direction + start; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *DAT_142c5bf48[];
extern const void *DAT_142c496c8[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = DAT_142c496c8;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14097b320
bool CheckIntersection<HalfSpace, Capsule>(const HalfSpace &arShape1,
                                     const Capsule &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = CalculateSupport(arShape1, dir);
    NiPoint3 opposite = Support(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace f4m_14097b320

// @f4 0x14098af80
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule>,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2091
namespace f4m_14098af90 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_uiShapeType_2), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared_2(const LineSegment& arSegment1, const LineSegment& arSegment2);

template<>
// src: PC_PDB_2019 0x14098af90
float CalculateDistanceDispatcher2<SweptShape<Capsule>, Sphere>::CalculateDistance(
    const SweptShape<Capsule>& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    float radius = capsule.radius;
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_2(arShape1.baseShape.axis, capsule.axis);
    radius += arShape1.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace f4m_14098af90

// @f4 0x14098b600
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::SweptShape<CombatMathUtilities::Point>,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2091
namespace f4m_14098b610 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_uiShapeType_2), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point {
public:
    ShapeData shape;
    NiPoint3 position;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098b610
float CalculateDistanceDispatcher2<SweptShape<Point>, Sphere>::CalculateDistance(
    const SweptShape<Point>& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    const float radius = capsule.radius;
    const float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule.axis, arShape1.baseShape.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace f4m_14098b610

// @f4 0x14098b840
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2091
namespace f4m_14098b850 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_uiShapeType_2), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098b850
float CalculateDistanceDispatcher2<SweptShape<Sphere>, Sphere>::CalculateDistance(
    const SweptShape<Sphere>& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    float radius = capsule.radius;
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule.axis, arShape1.baseShape.center);
    radius += arShape1.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace f4m_14098b850

// @f4 0x14098b940
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::AABB,CombatMathUtilities::AABB>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098b950 {
float CombatMathUtilities_CalculateDistanceSquared_5(const void* first, const void* second);  // squared distance between the two shapes

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance(const void* shapeA, const void* shapeB)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_5(shapeA, shapeB);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098b950

// @f4 0x14098ba90
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::AABB,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098baa0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_4(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_2(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098baa0

// @f4 0x14098bac0
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::AABB,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098bad0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_4(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_3(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098bad0

// @f4 0x14098bc30
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Box,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098bc40 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_6(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_4(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098bc40

// @f4 0x14098bc60
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Box,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098bc70 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_6(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_5(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098bc70

// @f4 0x14098bca0
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Capsule,CombatMathUtilities::Capsule>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098bcb0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_2(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_6(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_2(capsuleFirst->segment, capsuleSecond->segment);
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098bcb0

// @f4 0x14098be20
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Capsule,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098be30 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-distance template). The distance from the point to the capsule's
// surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_7(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098be30

// @f4 0x14098be60
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Capsule,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098be70 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the capsule and the sphere, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_8(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098be70

// @f4 0x14098bff0
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Cone,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098c000 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_9(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098c000

// @f4 0x14098c020
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Cone,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098c030 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_10(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098c030

// @f4 0x14098c310
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Point,CombatMathUtilities::AABB>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098c320 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_4(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_11(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098c320

// @f4 0x14098c340
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Point,CombatMathUtilities::Box>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098c350 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_6(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_12(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098c350

// @f4 0x14098c370
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Point,CombatMathUtilities::Capsule>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098c380 {
struct Point_14098c380
{
    float x, y, z;
};

class Sphere_14098c380
{
public:
    char pad[4];
    Point_14098c380 center;     // 0x04
    char pad10[0x20 - 0x10];
    float radius;               // 0x20
};

float CombatMathUtilities_CalculateDistanceSquared(const Point_14098c380* a, const Point_14098c380* b);

float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_13(const Sphere_14098c380* self, const Sphere_14098c380* other)
{
    float distSq = CombatMathUtilities_CalculateDistanceSquared(&other->center, &self->center);
    float r = other->radius;
    if (distSq <= r * r)
        return 0.0f;
    return sqrtf(distSq) - r;
}
}   // namespace f4m_14098c380

// @f4 0x14098c3b0
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Point,CombatMathUtilities::Cone>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098c3c0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_14(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098c3c0

// @f4 0x14098ccb0
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Sphere,CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> >::CalculateDistance   combatmathutilities.cpp:2090
namespace f4m_14098ccc0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_uiShapeType_2), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared_2(const LineSegment& arSegment1, const LineSegment& arSegment2);

template<>
// src: PC_PDB_2019 0x14098ccc0
float CalculateDistanceDispatcher2<Sphere, SweptShape<Capsule> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Capsule>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    float radius = capsule.radius;
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_2(capsule.axis, arShape2.baseShape.axis);
    radius += arShape2.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace f4m_14098ccc0

// @f4 0x14098cf70
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Sphere,CombatMathUtilities::SweptShape<CombatMathUtilities::Point> >::CalculateDistance   combatmathutilities.cpp:2090
namespace f4m_14098cf80 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_uiShapeType_2), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point {
public:
    ShapeData shape;
    NiPoint3 position;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098cf80
float CalculateDistanceDispatcher2<Sphere, SweptShape<Point> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Point>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    const float radius = capsule.radius;
    const float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule.axis, arShape2.baseShape.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace f4m_14098cf80

// @f4 0x14098d070
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Sphere,CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> >::CalculateDistance   combatmathutilities.cpp:2090
namespace f4m_14098d080 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_uiShapeType_2), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098d080
float CalculateDistanceDispatcher2<Sphere, SweptShape<Sphere> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Sphere>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    float radius = capsule.radius;
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule.axis, arShape2.baseShape.center);
    radius += arShape2.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace f4m_14098d080

// @f4 0x14098d170
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Sphere,CombatMathUtilities::AABB>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098d180 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_4(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_15(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14098d180

// @f4 0x14098d1b0
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Sphere,CombatMathUtilities::Box>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098d1c0 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_6(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_16(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14098d1c0

// @f4 0x14098d1f0
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Sphere,CombatMathUtilities::Capsule>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098d200 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_17(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098d200

// @f4 0x14098d250
// CombatMathUtilities::CalculateDistanceDispatcher2<CombatMathUtilities::Sphere,CombatMathUtilities::Cone>::CalculateDistance   combatmathutilities.cpp:2089
namespace f4m_14098d260 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_18(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14098d260

// @f4 0x14098eb90
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>,CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> >::CalculateDistance   combatmathutilities.cpp:2087
namespace f4m_14098eba0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned CombatMathUtilities_ShapeT_uiShapeType_2;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(static_cast<unsigned char>(CombatMathUtilities_ShapeT_uiShapeType_2)), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared_2(const LineSegment& arSegment1, const LineSegment& arSegment2);


template<>
// src: PC_PDB_2019 0x14098eba0
float CalculateDistanceDispatcher3<SweptShape<Sphere>, SweptShape<Sphere> >::CalculateDistance(
    const SweptShape<Sphere>& arShape1, const SweptShape<Sphere>& arShape2)
{
    Capsule capsules[2] = {
        Capsule(arShape2.baseShape, arShape2.sweep),
        Capsule(arShape1.baseShape, arShape1.sweep)
    };
    const Capsule& second = capsules[0];
    const Capsule& first = capsules[1];
    float secondRadius = second.radius;
    float firstRadius = first.radius;
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_2(first.axis, second.axis);
    float radius = firstRadius + secondRadius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace f4m_14098eba0

// @f4 0x14098f750
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>,CombatMathUtilities::Capsule>::CalculateDistance   combatmathutilities.cpp:2085
namespace f4m_14098f760 {
extern "C" {
extern char CombatMathUtilities_ShapeT_uiShapeType_2;
float CombatMathUtilities_CalculateDistanceSquared_2(const float* ray, const float* target);
}

// A capsule query: start point, radius, and end point.
struct CapsuleQuery {
    uint64_t header;
    float startX;
    float startY;
    float startZ;
    float radius;
    float endX;
    float endY;
    float endZ;
};

struct TargetShape {
    float header;
    float values[7];
    float radius;
};

struct QueryData {
    uint16_t flags;
    uint8_t mode;
    uint8_t reserved;
    float origin[3];
    float direction[3];
    float directionLengthSquared;
    float radius;
};

// Swept capsule against a shape: returns the penetration depth past the
// combined radii, or zero when the shapes do not reach each other.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance(const CapsuleQuery* capsule, const TargetShape* target)
{
    QueryData query;
    query.flags = 0;
    query.mode = CombatMathUtilities_ShapeT_uiShapeType_2;
    query.reserved = 0;

    float x = capsule->startX;
    float y = capsule->startY;
    float z = capsule->startZ;

    float dx = (x + capsule->endX) - x;
    float dy = (y + capsule->endY) - y;
    float dz = (z + capsule->endZ) - z;
    float radius = capsule->radius;

    query.origin[0] = x;
    query.origin[1] = y;
    query.origin[2] = z;
    query.direction[0] = dx;
    query.direction[1] = dy;
    query.direction[2] = dz;
    query.directionLengthSquared = dy * dy + dx * dx + dz * dz;
    query.radius = radius;

    float distance = CombatMathUtilities_CalculateDistanceSquared_2(query.origin, target->values);
    float combined = radius + target->radius;
    if (distance <= combined * combined)
        return 0.0f;
    return sqrtf(distance) - combined;
}
}   // namespace f4m_14098f760

// @f4 0x14098f9a0
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere>,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2085
namespace f4m_14098f9b0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_uiShapeType_2), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point {
public:
    ShapeData shape;
    NiPoint3 position;
};
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098f9b0
float CalculateDistanceDispatcher3<SweptShape<Sphere>, Point >::CalculateDistance(
    const SweptShape<Sphere>& arShape1, const Point& arShape2)
{
    Capsule capsule(arShape1.baseShape, arShape1.sweep);
    float radius = capsule.radius;
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule.axis, arShape2.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace f4m_14098f9b0

// @f4 0x14098fa80
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::AABB,CombatMathUtilities::AABB>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_14098fa90 {
float CombatMathUtilities_CalculateDistanceSquared_5(const void* first, const void* second);  // squared distance between the two shapes

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_2(const void* shapeA, const void* shapeB)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_5(shapeA, shapeB);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098fa90

// @f4 0x14098fc70
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::AABB,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_14098fc80 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_4(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_3(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098fc80

// @f4 0x14098fca0
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::AABB,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_14098fcb0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_4(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_4(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098fcb0

// @f4 0x14098feb0
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Box,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_14098fec0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_6(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_5(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14098fec0

// @f4 0x14098fee0
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Box,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_14098fef0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_6(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_6(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098fef0

// @f4 0x14098ff20
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Capsule,CombatMathUtilities::Capsule>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_14098ff30 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_2(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_7(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_2(capsuleFirst->segment, capsuleSecond->segment);
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14098ff30

// @f4 0x140990050
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Capsule,CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> >::CalculateDistance   combatmathutilities.cpp:2086
namespace f4m_140990060 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A line segment: start, direction (end - start) and the direction's squared length.
struct SegmentShape
{
	NiPoint3 m_start;
	NiPoint3 m_direction;
	float m_lengthSquared;

	SegmentShape(const NiPoint3& a_start, const NiPoint3& a_end)
	{
		m_direction = a_end - a_start;
		m_lengthSquared = m_direction.SqrLength();
		m_start = a_start;
	}
};

extern bool CombatMathUtilities_ShapeT_uiShapeType_2;

// A shape header: kind, a flag from a global setting.
struct ShapeHeader
{
	unsigned short m_kind;
	bool m_flag;
	bool m_unk03;

	ShapeHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_2), m_unk03(false) {}
};

// A capsule built on the stack: the header, the segment and the radius.
struct CapsuleShape : ShapeHeader
{
	SegmentShape m_segment;
	float m_radius;

	CapsuleShape(const NiPoint3& a_start, const NiPoint3& a_end, float a_radius) :
		m_segment(a_start, a_end), m_radius(a_radius)
	{
	}
};

float CombatMathUtilities_CalculateDistanceSquared_2(const NiPoint3* a_point, const SegmentShape* a_segment);

// The capsule given as input: start at +8, radius at +0x14, the vector to the end at +0x18.
struct CapsuleInput
{
	void* m_unk00;
	NiPoint3 m_start;
	float m_radius;
	NiPoint3 m_toEnd;
};

// A sphere: centre at +4, radius at +0x20.
struct SphereShape
{
	int m_unk00;
	NiPoint3 m_centre;
	float m_unk10;
	float m_unk14;
	float m_unk18;
	float m_unk1C;
	float m_radius;

	float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_8(const CapsuleInput* a_capsule);
};

// The distance between the surfaces of this sphere and a capsule; 0 when they touch or overlap.
float SphereShape::CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_8(const CapsuleInput* a_capsule)
{
	float capsuleRadius = a_capsule->m_radius;
	NiPoint3 start = a_capsule->m_start;
	CapsuleShape capsule(start, start + a_capsule->m_toEnd, capsuleRadius);
	float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_2(&m_centre, &capsule.m_segment);
	float radius = capsuleRadius + m_radius;
	if (distanceSquared <= radius * radius)
		return 0.0f;
	return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_140990060

// @f4 0x140990180
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Capsule,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_140990190 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-distance template). The distance from the point to the capsule's
// surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_9(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_140990190

// @f4 0x1409901c0
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Capsule,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_1409901d0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the capsule and the sphere, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_10(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1409901d0

// @f4 0x1409903f0
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Cone,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_140990400 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_11(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_140990400

// @f4 0x140990420
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Cone,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_140990430 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_12(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_140990430

// @f4 0x1409907a0
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Point,CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> >::CalculateDistance   combatmathutilities.cpp:2086
namespace f4m_1409907b0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_2;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_uiShapeType_2), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point {
public:
    ShapeData shape;
    NiPoint3 position;
};
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x1409907b0
float CalculateDistanceDispatcher3<Point, SweptShape<Sphere> >::CalculateDistance(
    const Point& arShape1, const SweptShape<Sphere>& arShape2)
{
    Capsule capsule(arShape2.baseShape, arShape2.sweep);
    float radius = capsule.radius;
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule.axis, arShape1.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace f4m_1409907b0

// @f4 0x140990880
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Point,CombatMathUtilities::AABB>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_140990890 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_4(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_13(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_140990890

// @f4 0x1409908b0
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Point,CombatMathUtilities::Box>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_1409908c0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_6(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_14(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_1409908c0

// @f4 0x1409908e0
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Point,CombatMathUtilities::Capsule>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_1409908f0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The distance from the point to the capsule's surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_15(PointShape* other, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1409908f0

// @f4 0x140990920
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Point,CombatMathUtilities::Cone>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_140990930 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_16(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_140990930

// @f4 0x140990a40
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Sphere,CombatMathUtilities::AABB>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_140990a50 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_4(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_17(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_140990a50

// @f4 0x140990a80
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Sphere,CombatMathUtilities::Box>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_140990a90 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_6(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_18(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_140990a90

// @f4 0x140990ac0
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Sphere,CombatMathUtilities::Capsule>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_140990ad0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_19(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_140990ad0

// @f4 0x140990b20
// CombatMathUtilities::CalculateDistanceDispatcher3<CombatMathUtilities::Sphere,CombatMathUtilities::Cone>::CalculateDistance   combatmathutilities.cpp:2084
namespace f4m_140990b30 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_20(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_140990b30

// @f4 0x14099ce60
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::AABB,CombatMathUtilities::AABB>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099ce70 {
float CombatMathUtilities_CalculateDistanceSquared_5(const void* first, const void* second);  // squared distance between the two shapes

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance(const void* shapeA, const void* shapeB)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_5(shapeA, shapeB);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099ce70

// @f4 0x14099cfb0
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::AABB,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099cfc0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_4(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_2(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099cfc0

// @f4 0x14099cfe0
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::AABB,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099cff0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_4(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_3(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099cff0

// @f4 0x14099d150
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Box,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d160 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_6(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_4(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099d160

// @f4 0x14099d180
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Box,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d190 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_6(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_5(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099d190

// @f4 0x14099d1c0
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Capsule,CombatMathUtilities::Capsule>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d1d0 {
struct Vec3 {
    float x, y, z;
};

struct Sphere {
    uint32_t kind;      // 0x00
    Vec3 center;        // 0x04
    uint64_t unk10;     // 0x10
    uint64_t unk18;     // 0x18
    float radius;       // 0x20
};

float CombatMathUtilities_CalculateDistanceSquared_2(const Vec3* a, const Vec3* b);

// src: reasoned name - gap between two bounding spheres (distance minus sum of radii), clamped to zero.
float ComputeSphereGap(const Sphere* a, const Sphere* b) {
    float distSq = CombatMathUtilities_CalculateDistanceSquared_2(&a->center, &b->center);
    float sum = a->radius + b->radius;
    float sumSq = sum * sum;
    if (distSq <= sumSq)
        return 0.0f;
    return sqrtf(distSq) - sum;
}
}   // namespace f4m_14099d1d0

// @f4 0x14099d340
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Capsule,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d350 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-distance template). The distance from the point to the capsule's
// surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_6(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099d350

// @f4 0x14099d380
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Capsule,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d390 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the capsule and the sphere, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_7(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099d390

// @f4 0x14099d510
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Cone,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d520 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_8(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099d520

// @f4 0x14099d540
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Cone,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d550 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_9(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099d550

// @f4 0x14099d6f0
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::HalfSpace,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d700 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<HalfSpace, Sphere>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(shapeA);
    const Sphere& sphere = static_cast<const Sphere&>(shapeB);
    const float distance = halfSpace.normal.x * sphere.center.x + halfSpace.normal.y * sphere.center.y +
                           halfSpace.normal.z * sphere.center.z - halfSpace.distance;
    if (distance <= sphere.radius)
        return 0.0f;
    return distance - sphere.radius;
}

}
}   // namespace f4m_14099d700

// @f4 0x14099d830
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Point,CombatMathUtilities::AABB>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d840 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_4(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_10(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099d840

// @f4 0x14099d860
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Point,CombatMathUtilities::Box>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d870 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_6(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_11(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099d870

// @f4 0x14099d890
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Point,CombatMathUtilities::Capsule>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d8a0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The distance from the point to the capsule's surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_12(PointShape* other, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099d8a0

// @f4 0x14099d8d0
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Point,CombatMathUtilities::Cone>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d8e0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_13(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099d8e0

// @f4 0x14099d940
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Point,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d950 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Point, Sphere>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const Point& point = static_cast<const Point&>(shapeA);
    const Sphere& sphere = static_cast<const Sphere&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    if (distanceSquared <= radius * radius)
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}

}
}   // namespace f4m_14099d950

// @f4 0x14099d990
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Sphere,CombatMathUtilities::Sphere>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099d9a0 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Sphere, Sphere>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const Sphere& otherSphere = static_cast<const Sphere&>(shapeB);
    const float offsetX = sphere.center.x - otherSphere.center.x;
    const float offsetY = sphere.center.y - otherSphere.center.y;
    const float offsetZ = sphere.center.z - otherSphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius + otherSphere.radius;
    if (distanceSquared <= radius * radius)
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}

}
}   // namespace f4m_14099d9a0

// @f4 0x14099dad0
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Sphere,CombatMathUtilities::AABB>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099dae0 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_4(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_14(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14099dae0

// @f4 0x14099db10
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Sphere,CombatMathUtilities::Box>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099db20 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_6(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_15(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14099db20

// @f4 0x14099db50
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Sphere,CombatMathUtilities::Capsule>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099db60 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_16(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099db60

// @f4 0x14099dbb0
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Sphere,CombatMathUtilities::Cone>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099dbc0 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_17(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14099dbc0

// @f4 0x14099dbf0
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Sphere,CombatMathUtilities::HalfSpace>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099dc00 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Sphere, HalfSpace>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(shapeB);
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const float distance = halfSpace.normal.Dot(sphere.center) - halfSpace.distance;
    const float radius = sphere.radius;
    if (distance <= radius)
        return 0.0f;
    return distance - radius;
}

}
}   // namespace f4m_14099dc00

// @f4 0x14099dc40
// CombatMathUtilities::CalculateDistanceDispatcher<CombatMathUtilities::Sphere,CombatMathUtilities::Point>::CalculateDistance   combatmathutilities.cpp:2093
namespace f4m_14099dc50 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Sphere, Point>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const Point& point = static_cast<const Point&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    if (distanceSquared <= radius * radius)
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}

}
}   // namespace f4m_14099dc50

// @f4 0x14099dcc0
// CombatMathUtilities::CalculateDistance   combatmathutilities.h:453
namespace f4m_14099dcd0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_4(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistance_12(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099dcd0

// @f4 0x14099dcf0
// CombatMathUtilities::CalculateDistance   combatmathutilities.h:455
namespace f4m_14099dd00 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_6(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistance_13(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099dd00

// @f4 0x14099dd20
// CombatMathUtilities::CalculateDistance   combatmathutilities.h:448
namespace f4m_14099dd30 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The distance from the point to the capsule's surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistance_14(PointShape* other, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099dd30

// @f4 0x14099dd60
// CombatMathUtilities::CalculateDistance   combatmathutilities.h:451
namespace f4m_14099dd70 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistance_15(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099dd70

// @f4 0x14099de40
// CombatMathUtilities::CalculateDistance   combatmathutilities.h:454
namespace f4m_14099de50 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_4(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistance_16(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_4(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14099de50

// @f4 0x14099de80
// CombatMathUtilities::CalculateDistance   combatmathutilities.h:456
namespace f4m_14099de90 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_6(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistance_17(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_6(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14099de90

// @f4 0x14099dec0
// CombatMathUtilities::CalculateDistance   combatmathutilities.h:449
namespace f4m_14099ded0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float CombatMathUtilities_CalculateDistance_18(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099ded0

// @f4 0x14099df20
// CombatMathUtilities::CalculateDistance   combatmathutilities.h:452
namespace f4m_14099df30 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistance_19(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_14099df30
