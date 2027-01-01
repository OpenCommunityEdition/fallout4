#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141a7f460
// hkbPlaneDockingTarget::hkbPlaneDockingTarget   hkbplanedockingtarget.cpp:15
namespace f4m_141a7f470 {
// src: PC_PDB_2019 0x141a7f470 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkbDockingTarget
{
public:
    hkbDockingTarget() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkbDockingTarget();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0xf];
};

struct hkVector4f
{
    hkVector4f(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

class hkbPlaneDockingTarget : public hkbDockingTarget
{
public:
    hkbPlaneDockingTarget(hkVector4f const&);

    hkBool m_active;   // 10 hkBool
    hkVector4f m_plane;   // 20 hkVector4f
};

hkbPlaneDockingTarget::hkbPlaneDockingTarget(hkVector4f const& plane)
    : m_active(), m_plane(*(const __m128*)((const uint8_t*)&plane + 0x0))
{
}
}   // namespace f4m_141a7f470

// @f4 0x141a7f490
// hkbPlaneDockingTarget::getDockedTransform   hkbplanedockingtarget.cpp:19
namespace f4m_141a7f4a0 {
class hkbDockingTarget : public hkReferencedObject
{
};

class hkbPlaneDockingTarget : public hkbDockingTarget
{
public:
    virtual void getDockedTransform(const hkQsTransformf& undockedTransform, float blendParam,
                                    float timeOffset, hkQsTransformf& dockedTransform);

private:
    hkBool m_active;
    hkVector4f m_plane;
};

// src: PC_PDB_2019 0x141a7f4a0
void hkbPlaneDockingTarget::getDockedTransform(const hkQsTransformf& undockedTransform,
                                              float, float, hkQsTransformf& dockedTransform)
{
    dockedTransform = undockedTransform;
    if (m_active)
    {
        hkVector4f& translation = dockedTransform.m_translation;
        hkVector4f projectedComponents;
        projectedComponents.setMul(translation, m_plane);
        hkVector4f normalSquares;
        normalSquares.setMul(m_plane, m_plane);
        const float normalLengthSquared = normalSquares.horizontalAdd<3>().getReal();
        const float projection = projectedComponents.horizontalAdd<3>().getReal();
        const float offset = (m_plane(3) - projection) / normalLengthSquared;
        const hkSimdFloat32 distance = hkSimdFloat32::convert(_mm_set1_ps(offset));
        translation.addMul(distance, m_plane);
        translation(3) = 1.0f;
    }
}
}   // namespace f4m_141a7f4a0
