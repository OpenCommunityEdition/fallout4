#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141a6b500
// hkbDockingDriver::getError   hkbdockingdriver.cpp:181
namespace f4m_141a6b510 {
class hkbBlendCurveUtils
{
public:
    static float computeFractionOfRemaining(int curve, float lastBlendParam, float blendParam);
};

class hkbDockingDriver
{
protected:
    void getError(const hkQsTransformf& transformA, const hkQsTransformf& transformB,
        float blendParam, float lastBlendParam, hkQsTransformf& error);
};

// src: PC_PDB_2019 0x141a6b510
void hkbDockingDriver::getError(const hkQsTransformf& transformA, const hkQsTransformf& transformB,
    float blendParam, float lastBlendParam, hkQsTransformf& error)
{
    error.m_rotation.setMulInverse(transformB.m_rotation, transformA.m_rotation);
    error.m_translation.setSub(transformB.m_translation, transformA.m_translation);
    const float t = hkbBlendCurveUtils::computeFractionOfRemaining(0, lastBlendParam, blendParam);
    if (t > 0.0f)
    {
        if (t >= 1.0f)
        {
            return;
        }
        hkVector4f identityPart;
        const hkSimdFloat32 oneMinusT = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - hkSimdFloat32(t);
        const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        error.m_translation.mul(hkSimdFloat32(t));
        identityPart.set(zero, zero, zero, oneMinusT);
        const float signedT = (error.m_rotation.getReal() < 0.0f) ? -t : t;
        hkSimdFloat32 signedTS; signedTS.setFromFloat(signedT);
        error.m_rotation.m_vec.setAddMul(identityPart, error.m_rotation.m_vec, signedTS);
        error.m_rotation.normalize();
    }
    else
    {
        error.m_rotation.setIdentity();
        error.m_translation.setZero();
    }
}
}   // namespace f4m_141a6b510
