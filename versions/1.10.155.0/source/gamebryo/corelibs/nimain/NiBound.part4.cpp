#include "f4_common.h"
#include <math.h>
#include <cmath>

// @f4 0x141bb1a80
// NiBound::ComputeFromData   nibound.cpp:189
namespace f4m_141bb1a90 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3& other) const {
        NiPoint3 sum(x + other.x, y + other.y, z + other.z);
        return sum;
    }
    NiPoint3 operator*(float factor) const {
        NiPoint3 product(x * factor, y * factor, z * factor);
        return product;
    }
    float DistanceSquared(const NiPoint3& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return dx * dx + dy * dy + dz * dz;
    }
};

extern const NiPoint3 NiPoint3_ZERO;
struct NiBound {
    NiPoint3 center;
    float radius;
    void ComputeFromData(int count, const NiPoint3* points);
};

// src: reasoned from the Gamebryo bounding sphere layout and point-cloud calculation.
void NiBound::ComputeFromData(int count, const NiPoint3* points)
{
    if (count <= 0) {
        center = NiPoint3_ZERO;
        radius = 0.0f;
        return;
    }
    NiPoint3 low = points[0];
    NiPoint3 high = low;
    for (int i = 1; i < count; ++i) {
        if (low.x > points[i].x) low.x = points[i].x;
        if (low.y > points[i].y) low.y = points[i].y;
        if (low.z > points[i].z) low.z = points[i].z;
        if (high.x < points[i].x) high.x = points[i].x;
        if (high.y < points[i].y) high.y = points[i].y;
        if (high.z < points[i].z) high.z = points[i].z;
    }
    center = (high + low) * 0.5f;
    float maxSquared = 0.0f;
    for (int i = 0; i < count; ++i) {
        const float squared = points[i].DistanceSquared(center);
        if (squared > maxSquared)
            maxSquared = squared;
    }
    radius = sqrtf(maxSquared);
}
}   // namespace f4m_141bb1a90

// @f4 0x141bb2150
// NiBound::FindIntersect   nibound.cpp:78
namespace f4m_141bb2160 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3& operator-=(const NiPoint3& p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
    NiPoint3& operator+=(const NiPoint3& p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3& operator*=(float factor) {
        x *= factor;
        y *= factor;
        z *= factor;
        return *this;
    }
    float dot(const NiPoint3& p) const { return x * p.x + y * p.y + z * p.z; }
};

struct NiBound {
    NiPoint3 center;
    float radius;
};
extern float NiPoint3_Unitize(NiPoint3*);

// src: REASONED from the moving-sphere intersection time, contact point and paired normals
bool FindMovingSphereContact(float maxTime, const NiBound& first, const NiPoint3& firstVelocity,
                             const NiBound& second, const NiPoint3& secondVelocity,
                             float& time, NiPoint3& point, bool wantNormals,
                             NiPoint3& firstNormal, NiPoint3& secondNormal) {
    NiPoint3 velocity = secondVelocity;
    velocity -= firstVelocity;
    float speedSquared = velocity.dot(velocity);
    NiPoint3 offset = second.center;
    offset -= first.center;
    float distanceSquared = offset.dot(offset);
    float radii = second.radius + first.radius;
    float radiusSquared = radii * radii;
    if (speedSquared > 0.0f) {
        float approach = offset.dot(velocity);
        if (approach <= 0.0f) {
            float travel = maxTime * speedSquared;
            if (-travel <= approach || maxTime * (travel + 2.0f * approach) + distanceSquared <= radiusSquared) {
                float separation = distanceSquared - radiusSquared;
                float discriminant = approach * approach - speedSquared * separation;
                if (discriminant >= 0.0f) {
                    if (separation <= 0.0f) {
                        time = 0.0f;
                        point = second.center;
                        point += first.center;
                        point *= 0.5f;
                        if (wantNormals) {
                            firstNormal = NiPoint3(offset);
                            NiPoint3_Unitize(&firstNormal);
                            secondNormal = firstNormal;
                            secondNormal *= -1.0f;
                        }
                    } else {
                        time = -(approach + sqrtf(discriminant)) / speedSquared;
                        if (time < 0.0f)
                            time = 0.0f;
                        else if (time > maxTime)
                            time = maxTime;
                        NiPoint3 direction = velocity;
                        direction *= time;
                        direction += offset;
                        NiPoint3 displacement = firstVelocity;
                        displacement *= time;
                        point = direction;
                        point *= first.radius / radii;
                        point += displacement;
                        point += first.center;
                        if (wantNormals) {
                            firstNormal = direction;
                            NiPoint3_Unitize(&firstNormal);
                            secondNormal = firstNormal;
                            secondNormal *= -1.0f;
                        }
                    }
                    return true;
                }
            }
            return false;
        }
    }
    if (distanceSquared <= radiusSquared) {
        time = 0.0f;
        point = second.center;
        point += first.center;
        point *= 0.5f;
        if (wantNormals) {
            firstNormal = offset;
            NiPoint3_Unitize(&firstNormal);
            secondNormal = firstNormal;
            secondNormal *= -1.0f;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141bb2160

// @f4 0x142aef130
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142aef140 {
extern float DAT_142d055b0;
extern float DAT_142d055b4;
extern float ISQRT_ADDITIVE_CONSTANT_f;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT()
{
    float divisor = DAT_142d055b0;
    float factor = DAT_142d055b4;
    ISQRT_ADDITIVE_CONSTANT_f = factor / sqrtf(divisor);
}
}   // namespace f4m_142aef140

// @f4 0x142aef150
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142aef160 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142c5d278;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_FACTOR_f;

void init_ISQRT_FACTOR()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142c5d278;
    float val3 = DAT_142d055b4;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_f = result;
}
}   // namespace f4m_142aef160
