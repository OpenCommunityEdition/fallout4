#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141a7f0a0
// hkbLineDockingTarget::hkbLineDockingTarget   hkblinedockingtarget.cpp:18
namespace f4m_141a7f0b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    uint8_t m10;
    uint8_t m10_hi; // +0x10
    uint8_t pad12[0x2];
    int m14; // +0x14
    uint8_t pad18[0x8];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
};


extern __m128 DAT_143828480;
extern __m128 DAT_143828650;
extern unsigned char DAT_142e00b28[];

Object* hkbLineDockingTarget_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = DAT_142e00b28;
    apArg1->m10 = 0x1; apArg1->m10_hi = 0x1;
    apArg1->m14 = 0;
    apArg1->m20 = _mm_setzero_ps();
    apArg1->m30 = DAT_143828650;
    apArg1->m40 = DAT_143828480;
    (&apArg1->m50)[0] = _mm_setzero_ps();
    apArg1->m60 = DAT_143828650;
    apArg1->m70 = DAT_143828480;
    return apArg1;
}
}   // namespace f4m_141a7f0b0

// @f4 0x141a7f100
// hkbLineDockingTarget::getDockedTransform   hkblinedockingtarget.cpp:24
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141a7f110 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkbLineDockingTarget141a7f110 {
public:
    virtual void getDockedTransform(const hkQsTransformf &undockedTransform, float blendParam, float timeOffset,
                                    hkQsTransformf &dockedTransform);
    char m_pad[8];
    bool m_active;
    bool m_constrainRotation;
    float m_lineParam;
    hkQsTransformf m_endPointA;
    hkQsTransformf m_endPointB;
};

// src: PC_PDB_2019 0x141a7f110
void hkbLineDockingTarget141a7f110::getDockedTransform(const hkQsTransformf &undockedTransform, float blendParam,
                                                      float timeOffset, hkQsTransformf &dockedTransform) {
    if (m_active) {
        hkVector4f line;
        line.setSub(m_endPointB.m_translation, m_endPointA.m_translation);
        if (line.dot<3>(line).getReal() > 0.0f) {
            hkVector4f d;
            d.setSub(undockedTransform.m_translation, m_endPointA.m_translation);
            hkSimdFloat32 t = d.dot<3>(line) / line.dot<3>(line);
            float zero = 0.0f;
            float one = 1.0f;
            float tt = t.getReal();
            m_lineParam = hkMath::clamp(tt, zero, one);
        } else {
            m_lineParam = 0.0f;
        }
        hkSimdFloat32 t;
        t.setFromFloat(m_lineParam);
        dockedTransform.setInterpolate4(m_endPointA, m_endPointB, t);
        if (!m_constrainRotation) {
            dockedTransform.m_rotation = undockedTransform.m_rotation;
        }
    } else {
        dockedTransform = undockedTransform;
    }
}
}   // namespace f4m_141a7f110
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
