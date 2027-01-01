#include "f4_common.h"
#include "NiObject.h"
#include <xmmintrin.h>
#include <cmath>
#include <math.h>

// @f4 0x141c795d0
// NiPSysSphereEmitter::IsEqual   nipsyssphereemitter.cpp:118
namespace f4m_141c795e0 {
extern "C" bool NiPSysVolumeEmitter_IsEqual(void* a, void* b);

struct Obj_141c795e0 {
    uint8_t unk00[0x78];
    float value78;
};

extern "C" bool NiPSysSphereEmitter_IsEqual(Obj_141c795e0* self, Obj_141c795e0* other)
{
    if (!NiPSysVolumeEmitter_IsEqual(self, other)) {
        return false;
    }
    if (self->value78 != other->value78) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c795e0

// @f4 0x141c79800
// NiPSysSphereEmitter::ComputeVolumeInitialPositionAndVelocity   nipsyssphereemitter.cpp:43
namespace f4m_141c79810 {
struct Point3 {
    float x, y, z;

    Point3() {}
    Point3(const Point3 &other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    Point3(float x, float y, float z) : x(x), y(y), z(z) {}

    Point3 &operator=(const Point3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct __declspec(align(16)) PackedPoint {
    __m128 packed;

    PackedPoint() {}
    PackedPoint(const Point3 &p) {
        packed.m128_f32[0] = p.x;
        packed.m128_f32[1] = p.y;
        packed.m128_f32[2] = p.z;
    }
    operator Point3() const {
        return Point3(packed.m128_f32[0], packed.m128_f32[1], packed.m128_f32[2]);
    }

    PackedPoint operator*(float scale) const {
        PackedPoint result;
        result.packed = _mm_mul_ps(packed, _mm_set1_ps(scale));
        return result;
    }

    PackedPoint &operator+=(PackedPoint rhs) {
        packed = _mm_add_ps(packed, rhs.packed);
        return *this;
    }

    PackedPoint operator+(PackedPoint rhs) const {
        PackedPoint sum = *this;
        sum += rhs;
        return sum;
    }
};

struct Matrix3 {
    float entry[3][4];
    Point3 rotate(const Point3 &point) const {
        const float y = point.y;
        const float x = point.x;
        const float z = point.z;
        const float axisYToY = entry[1][1] * y;
        const float axisYToZ = entry[1][2] * y;
        return Point3(entry[0][0] * x + entry[1][0] * y + entry[2][0] * z,
                      entry[0][1] * x + axisYToY + entry[2][1] * z,
                      entry[0][2] * x + axisYToZ + entry[2][2] * z);
    }
};

struct Transform {
    Matrix3 rotation;
    Point3 translation;
    float scale;

    Point3 apply(Point3 point) const {
        PackedPoint offset(translation);
        PackedPoint transformed;
        transformed.packed.m128_f32[0] = rotation.entry[0][0] * point.x +
                                         rotation.entry[1][0] * point.y +
                                         rotation.entry[2][0] * point.z;
        transformed.packed.m128_f32[1] = rotation.entry[0][1] * point.x +
                                         rotation.entry[1][1] * point.y +
                                         rotation.entry[2][1] * point.z;
        transformed.packed.m128_f32[2] = rotation.entry[0][2] * point.x +
                                         rotation.entry[1][2] * point.y +
                                         rotation.entry[2][2] * point.z;
        return offset + transformed * scale;
    }
};

struct NiPSysSphereEmitter {
    unsigned char volumeEmitterState[0x78];
    float radius;
};

extern float BSRandom_Float0To1();
extern float NI_TWO_PI;
extern const float DAT_142c4b1dc;
extern float s_fSinTableA[512], s_fCosTableA[512];

inline void sinCos(float angle, float &sine, float &cosine) {
    const int index = int((DAT_142c4b1dc / NI_TWO_PI) * angle) & 511;
    sine = s_fSinTableA[index];
    cosine = s_fCosTableA[index];
}

void NiPSysSphereEmitter_ComputeVolumeInitialPositionAndVelocity(const NiPSysSphereEmitter &emitter, const Transform &transform, Point3 &position,
                   Point3 &velocity) {
    const float radius = BSRandom_Float0To1() * emitter.radius;
    const float azimuthSample = BSRandom_Float0To1();
    const float azimuth = NI_TWO_PI * azimuthSample;
    const float polarSample = BSRandom_Float0To1();
    const float polar = NI_TWO_PI * polarSample;
    float azimuthSin, azimuthCos;
    sinCos(azimuth, azimuthSin, azimuthCos);
    float polarSin, polarCos;
    sinCos(polar, polarSin, polarCos);
    position.x = radius * polarSin * azimuthCos;
    position.y = radius * polarSin * azimuthSin;
    position.z = polarCos * radius;
    position = transform.apply(position);
    velocity = transform.rotation.rotate(velocity);
}
}   // namespace f4m_141c79810

// @f4 0x142af3d40
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af3d50 {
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
}   // namespace f4m_142af3d50

// @f4 0x142af3d60
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af3d70 {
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
}   // namespace f4m_142af3d70
