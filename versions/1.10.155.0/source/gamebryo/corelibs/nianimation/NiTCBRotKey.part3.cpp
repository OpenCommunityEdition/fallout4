#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c54850
// NiTCBRotKey::Equal   nitcbrotkey.cpp:37
namespace f4m_141c54860 {
class NiQuaternion {
public:
    bool operator==(const NiQuaternion& q) const
    {
        return m_fW == q.m_fW && m_fX == q.m_fX && m_fY == q.m_fY && m_fZ == q.m_fZ;
    }
    float m_fW, m_fX, m_fY, m_fZ;
};

bool NiQuaternion_op_equals(const NiQuaternion& q0, const NiQuaternion& q1);

class NiAnimationKey {
public:
    float m_fTime;
};

class NiRotKey : public NiAnimationKey {
protected:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);
public:
    NiQuaternion m_quat;
};

class NiTCBRotKey : public NiRotKey {
protected:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);
public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiQuaternion m_A;
    NiQuaternion m_B;
};

// src: PC_PDB_2019 0x141c54860
bool NiTCBRotKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if (!NiRotKey::Equal(key0, key1))
        return false;

    const NiTCBRotKey& tcb0 = (const NiTCBRotKey&)key0;
    const NiTCBRotKey& tcb1 = (const NiTCBRotKey&)key1;

    return tcb0.m_fTension == tcb1.m_fTension &&
        tcb0.m_fContinuity == tcb1.m_fContinuity &&
        tcb0.m_fBias == tcb1.m_fBias &&
        tcb0.m_A == tcb1.m_A &&
        NiQuaternion_op_equals(tcb0.m_B, tcb1.m_B);
}
}   // namespace f4m_141c54860

// @f4 0x142af2250
// `dynamic initializer for 'ISQRT_ADDITIVE_CONSTANT''   niquaternion.inl:220
namespace f4m_142af2260 {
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
}   // namespace f4m_142af2260

// @f4 0x142af2270
// `dynamic initializer for 'ISQRT_FACTOR''   niquaternion.inl:222
namespace f4m_142af2280 {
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
}   // namespace f4m_142af2280
