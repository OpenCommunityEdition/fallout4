#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141db5100
// bhkWorldM::CheckForMove   bhkworldm.cpp:29
namespace f4m_141db5110 {
class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {}
    float operator()(int i) const { return reinterpret_cast<const float*>(&m_quad)[i]; }

    __m128 m_quad;
};

extern const __m128 DAT_142c68f70;

class bhkWorld
{
public:
    virtual ~bhkWorld();

    void SethkOrigin(const hkVector4f& arOrigin);

    uint8_t unk08[0x48];
    hkVector4f hkOrigin;
    uint8_t unk60[0x120];
};

class bhkWorldM : public bhkWorld
{
public:
    bool CheckForMove(const hkVector4f& arPos);

protected:
    void CalcNewCenter(hkVector4f& arCenter);

public:
    hkVector4f WorldTotalSize;
    hkVector4f BorderSize;
    hkVector4f BroadPhaseSize;
};

// src: PC_PDB_2019 0x141db5110
bool bhkWorldM::CheckForMove(const hkVector4f& arPos)
{
    hkVector4f origin = hkOrigin;
    hkVector4f diff;
    diff.m_quad = _mm_sub_ps(arPos.m_quad, origin.m_quad);
    bool bMove = false;
    for (uint32_t i = 0; i < 3; ++i)
    {
        if (bMove)
            break;
        bMove = fabsf(diff(i)) >= BorderSize(i);
    }
    if (bMove)
    {
        hkVector4f center = arPos;
        CalcNewCenter(center);
        __m128 delta = _mm_sub_ps(center.m_quad, origin.m_quad);
        __m128 absDelta = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(delta), 1), 1));
        bMove = (_mm_movemask_ps(_mm_cmple_ps(absDelta, DAT_142c68f70)) & 7) != 7;
        if (bMove)
            SethkOrigin(center);
    }
    return bMove;
}
}   // namespace f4m_141db5110
