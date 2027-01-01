#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <math.h>

// @f4 0x142011010
// hclVolumeConstraint::_calculateFramePosition   hclvolumeconstraint.cpp:18
namespace f4m_142011020 {
// void hclVolumeConstraint::_calculateFramePosition(hkTransformf& instanceTransform, hkVector4f const* positionsIn) const
// src: PC_PDB_2019 0x142011020
struct hkVector4f_142011020
{
    __m128 m_quad;
};

struct FrameData_142011020
{
    hkVector4f_142011020 m_frameVector;
    unsigned short m_particleIndex;
    float m_weight;
    char pad[8];
};

struct hkTransformf_142011020
{
    hkVector4f_142011020 m_rotation[3];
    hkVector4f_142011020 m_translation;
};

struct hclVolumeConstraint_142011020
{
    char pad[0x20];
    FrameData_142011020* m_frameDatas;
    int m_frameDatasSize;
    int m_frameDatasCapacity;
    void hclVolumeConstraint_calculateFramePosition(hkTransformf_142011020& instanceTransform, const hkVector4f_142011020* positionsIn) const;
};

void hclVolumeConstraint_142011020::hclVolumeConstraint_calculateFramePosition(hkTransformf_142011020& instanceTransform, const hkVector4f_142011020* positionsIn) const
{
    const int numFrames = m_frameDatasSize;
    const FrameData_142011020* fd = m_frameDatas;
    __m128 pos = _mm_setzero_ps();
    for (int i = 0; i < numFrames; i++, fd++)
    {
        pos = _mm_add_ps(pos, _mm_mul_ps(_mm_set1_ps(fd->m_weight), positionsIn[fd->m_particleIndex].m_quad));
    }
    instanceTransform.m_translation.m_quad = pos;
}
}   // namespace f4m_142011020
