#include "f4_common.h"
#include <math.h>

// @f4 0x141c53540
// NiTCBPosKey::ComputeMaxCurvature   nitcbposkey.cpp:198
namespace f4m_141c53550 {
struct CurvePoint {
    float x, y, z;
    CurvePoint() {}
    CurvePoint &operator=(const CurvePoint &r) {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
    CurvePoint(float a, float b, float c) : x(a), y(b), z(c) {}
    CurvePoint operator*(float s) const { return CurvePoint(x * s, y * s, z * s); }
    CurvePoint operator+(const CurvePoint &r) const {
        return CurvePoint(x + r.x, y + r.y, z + r.z);
    }
    CurvePoint cross(const CurvePoint &r) const {
        return CurvePoint(y * r.z - z * r.y, z * r.x - x * r.z, x * r.y - y * r.x);
    }
    float squaredLength() const { return x * x + y * y + z * z; }
};

struct CubicPositionKey {
    float time;
    CurvePoint position;
    float tension, continuity, bias;
    CurvePoint incoming, outgoing, quadratic, cubic;
};

extern int NiPosKey_ms_iSampleSize;
extern float NiPosKey_ms_fSampleDelta;

float NiTCBPosKey_ComputeMaxCurvature(const CubicPositionKey *keys, unsigned count) {
    float maximum = 0.0f;
    for (unsigned i = 0; i < count - 1; ++i) {
        const CubicPositionKey &key = keys[i];
        CurvePoint velocity, acceleration, normal;
        for (int sample = 0; sample <= NiPosKey_ms_iSampleSize; ++sample) {
            float t = sample * NiPosKey_ms_fSampleDelta;
            velocity = key.outgoing + (key.quadratic * 2.0f + key.cubic * (3.0f * t)) * t;
            acceleration = key.quadratic * 2.0f + key.cubic * (6.0f * t);
            normal = velocity.cross(acceleration);
            float speedSquared = velocity.squaredLength();
            float value = sqrtf(normal.squaredLength()) / speedSquared;
            if (value > maximum)
                maximum = value;
        }
    }
    return maximum;
}
}   // namespace f4m_141c53550
