#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14123c2d0
// CombatAIFormulas::CalcCircleAngle   combataiformulas_closemovement.cpp:153
namespace f4m_14123c2e0 {
class TESCombatStyle {
public:
    char pad[0x7c];
    float fAngleFactor;
};

class Actor {
public:
    TESCombatStyle* GetCombatStyle() const;
    char pad[0xd0];
    __m128 location;
};

namespace BSRandom {
    float Float(float arMin, float arMax);
}

float LerpByFactor(float aflValue, float aflMin, float aflMax);
float Actor_GetWidth(Actor* apActor);

extern const float DAT_14371e908;
extern const float DAT_14371e8f0;
extern const float DAT_14371e920;
extern const float DAT_14371e998;
extern const float DAT_14371e9b0;
extern Actor* TESObjectREFR_pPlayerRefr;
extern const __m128 DirectX_g_XMInfinity;
extern const float RAD_TO_DEG;
extern const float DEG_1;

class CombatAIFormulas {
public:
    static float CalcCircleAngle(Actor* apActor, Actor* apTarget);
};

// src: PC_PDB_2019 0x14123c2e0
float CombatAIFormulas::CalcCircleAngle(Actor* apActor, Actor* apTarget)
{
    TESCombatStyle* pCombatStyle = apActor->GetCombatStyle();
    float fRandomLimit = LerpByFactor(pCombatStyle->fAngleFactor, DAT_14371e8f0, DAT_14371e908);
    float fRandomAngle = BSRandom::Float(DAT_14371e8f0, fRandomLimit);
    if (apTarget && apTarget == TESObjectREFR_pPlayerRefr)
        fRandomAngle *= DAT_14371e920;
    float fMinWidth = DAT_14371e998;
    float fWidthScale = DAT_14371e9b0;

    float fWidth = Actor_GetWidth(apActor) * fWidthScale;
    float fClampedWidth = (fWidth > fMinWidth) ? fWidth : fMinWidth;

    __m128 posA = _mm_load_ps(reinterpret_cast<const float*>(&apActor->location));
    __m128 posB = _mm_load_ps(reinterpret_cast<const float*>(&apTarget->location));
    __m128 delta = _mm_sub_ps(posA, posB);
    __m128 sq = _mm_mul_ps(delta, delta);
    __m128 sh = _mm_shuffle_ps(sq, sq, 0x66);
    sq = _mm_add_ss(sq, sh);
    sh = _mm_shuffle_ps(sh, sh, 0x55);
    sq = _mm_add_ss(sq, sh);
    __m128 distance = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
    __m128 limited = _mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, distance), distance);
    float fAngle = fClampedWidth / _mm_cvtss_f32(limited);
    fAngle *= RAD_TO_DEG;
    fAngle = (fAngle > fRandomAngle) ? fAngle : fRandomAngle;
    float fMaxAngle = DAT_14371e908;
    fAngle = (fAngle < fMaxAngle) ? fAngle : fMaxAngle;
    return DEG_1 * fAngle;
}
}   // namespace f4m_14123c2e0
