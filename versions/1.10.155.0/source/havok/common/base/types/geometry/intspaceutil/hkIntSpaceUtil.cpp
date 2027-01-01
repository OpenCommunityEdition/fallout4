#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141699520
// hkIntSpaceUtil::set   hkintspaceutil.cpp:20
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141699530 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatTwo hkMath_hkSse_floatTwo

extern const float DAT_142d8342c;
extern const float DAT_142c7a5e0;

class hkIntSpaceUtil
{
public:
    void set(const hkAabb& aabb);

private:
    hkVector4f m_offsetLow;
    hkVector4f m_offsetHigh;
    hkVector4f m_scale;
    hkVector4f m_inverseScale;
    hkAabb m_aabb;
};

// src: PC_PDB_2019 0x141699530
void hkIntSpaceUtil::set(const hkAabb& aabb)
{
    m_aabb = aabb;
    hkVector4f range;
    range.setSub(aabb.m_max, aabb.m_min);
    hkVector4f inverseRange;
    inverseRange.setReciprocal3(range);

    float cells = DAT_142d8342c;
    hkVector4f cellSize;
    cellSize.setMul(hkSimdFloat32::fromFloat(cells), range);
    cells = DAT_142c7a5e0;
    m_scale.setMul(hkSimdFloat32::fromFloat(cells), inverseRange);
    m_offsetLow.setNeg<4>(aabb.m_min);
    m_offsetHigh.setAdd(cellSize, m_offsetLow);
    m_scale.zeroComponent<3>();
    m_offsetLow.zeroComponent<3>();
    m_offsetHigh.zeroComponent<3>();
    m_inverseScale.setReciprocal4(m_scale);
    m_inverseScale.zeroComponent<3>();
}
}   // namespace f4m_141699530
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
