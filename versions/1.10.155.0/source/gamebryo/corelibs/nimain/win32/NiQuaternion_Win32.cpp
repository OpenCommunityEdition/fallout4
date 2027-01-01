#include "f4_common.h"
#include <math.h>
#include <cmath>

// @f4 0x141bc68b0
// NiQuaternion::Exp   niquaternion_win32.cpp:23
namespace f4m_141bc68c0 {
// src: reasoned name unknown; kept as the placeholder.

// A rotation quaternion: w, then the vector part.
class Type_141ba8a70 {
public:
    Type_141ba8a70(float afW, float afX, float afY, float afZ);

    static Type_141ba8a70 NiQuaternion_Exp(const Type_141ba8a70& q);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// Sine and cosine of an angle.
inline void SinCos141bc68c0(float fAngle, float& fSin, float& fCos)
{
    fSin = sinf(fAngle);
    fCos = cosf(fAngle);
}

// The exponential of a pure quaternion: (cos |v|, sin |v| * v / |v|).
Type_141ba8a70 Type_141ba8a70::NiQuaternion_Exp(const Type_141ba8a70& q)
{
    float fAngle = sqrtf(q.m_fX * q.m_fX + q.m_fY * q.m_fY + q.m_fZ * q.m_fZ);
    float fSin, fCos;
    SinCos141bc68c0(fAngle, fSin, fCos);
    float fCoeff;
    if (fabsf(fSin) < 0.001f)
        fCoeff = 1.0f;
    else
        fCoeff = fSin / fAngle;
    return Type_141ba8a70(fCos, fCoeff * q.m_fX, fCoeff * q.m_fY, fCoeff * q.m_fZ);
}
}   // namespace f4m_141bc68c0

// @f4 0x142aef9b0
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142aef9c0 {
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
}   // namespace f4m_142aef9c0

// @f4 0x142aef9d0
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142aef9e0 {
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
}   // namespace f4m_142aef9e0
