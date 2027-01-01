#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <cmath>

// @f4 0x141c7e110
// PackParticleStripUtil_GetVerts   bsstrippsysdata.cpp:290
namespace f4m_141c7e120 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 &operator+=(const NiPoint3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3 &operator-=(const NiPoint3 &p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    float dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
    NiPoint3 cross(const NiPoint3 &p) const {
        return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
    }
    void unitize() {
        float square = y * y;
        square += x * x;
        square += z * z;
        float length = sqrtf(square);
        if (length > 1e-6f) {
            float scale = 1.0f / length;
            x *= scale;
            y *= scale;
            z *= scale;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};

struct __declspec(align(16)) NiMatrix3 {
    float entry[3][4];
    NiPoint3 rotate(const NiPoint3 &p) const {
        return NiPoint3(entry[0][0] * p.x + entry[1][0] * p.y + entry[2][0] * p.z,
                        entry[0][1] * p.x + entry[1][1] * p.y + entry[2][1] * p.z,
                        entry[0][2] * p.x + entry[1][2] * p.y + entry[2][2] * p.z);
    }
};

extern float NiPoint3_Unitize(NiPoint3 *);
extern void NiMatrix3_MakeRotation(NiMatrix3 *, float angle, float x, float y, float z);

struct SectionFrame {
    const NiPoint3 *direction, *firstAxis, *secondAxis;
};

bool PackParticleStripUtil_GetVerts_f(const SectionFrame *frame, const NiPoint3 &center, const NiPoint3 *next,
                   float width, NiPoint3 *points, NiPoint3 *axes, NiPoint3 &direction) {
    NiPoint3 first, second;
    if (!frame->direction && !next)
        return false;
    // At the last point, carry the previous frame forward.
    if (!next) {
        direction = *frame->direction;
        NiPoint3 axis = direction.cross(*frame->direction);
        axis.unitize();
        float cosine = direction.dot(*frame->direction);
        float angle = cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f) : 3.14159265f;
        NiMatrix3 rotation;
        NiMatrix3_MakeRotation(&rotation, angle, axis.x, axis.y, axis.z);
        first = rotation.rotate(*frame->firstAxis);
        second = rotation.rotate(*frame->secondAxis);
    } else if (!frame->direction) {
        direction = *next;
        direction -= center;
        // Build the initial frame from the outgoing segment.
        NiPoint3 seed(0.0f, 0.1f, 1.0f);
        seed.unitize();
        second = seed.cross(direction);
        second.unitize();
        first = second.cross(direction);
        first.unitize();
    } else {
        // At an interior point, bisect the incoming and outgoing directions.
        NiPoint3 delta = *next - center;
        delta.unitize();
        direction = delta;
        direction += *frame->direction;
        NiPoint3_Unitize(&direction);
        NiPoint3 axis = direction.cross(*frame->direction);
        axis.unitize();
        float cosine = direction.dot(*frame->direction);
        float angle = cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f) : 3.14159265f;
        NiMatrix3 rotation;
        NiMatrix3_MakeRotation(&rotation, angle, axis.x, axis.y, axis.z);
        first = rotation.rotate(*frame->firstAxis);
        second = rotation.rotate(*frame->secondAxis);
    }
    NiPoint3_Unitize(&direction);
    NiPoint3 side = second * (0.5f * width);
    points[0] = center;
    points[0] += side;
    points[1] = center;
    points[1] -= side;
    side = first * (0.5f * width);
    points[2] = center;
    points[2] += side;
    points[3] = center;
    points[3] -= side;
    axes[0] = first;
    axes[1] = second;
    return true;
}
}   // namespace f4m_141c7e120

// @f4 0x142af3f00
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af3f10 {
extern "C" float DAT_142d055b0;
extern "C" float DAT_142d055b4;
extern "C" float ISQRT_ADDITIVE_CONSTANT_f;

void init_ISQRT_ADDITIVE_CONSTANT()
{
    float val1 = DAT_142d055b0;
    float val2 = DAT_142d055b4;
    
    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_f = result;
}
}   // namespace f4m_142af3f10

// @f4 0x142af3f20
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af3f30 {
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
}   // namespace f4m_142af3f30
