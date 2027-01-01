#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x140390de0
// BGSWorldLocation::GetDistance   bgsworldlocation.cpp:128
namespace f4m_140390df0 {
// The distance returned for mismatched parents.  src: reasoned name
extern "C" float DAT_142c48d68;

// The positioned point.  src: reasoned name
struct PositionedPoint {
    float m_fX;            // +0x00
    float m_fY;            // +0x04
    float m_fZ;            // +0x08
    uint8_t m_pad00c[4];
    void* m_pField10;      // +0x10
};

// Returns the distance between two points that share a parent.  src: reasoned name
float BGSWorldLocation_GetDistance(PositionedPoint* a, PositionedPoint* b)
{
    if (a->m_pField10 != b->m_pField10)
        return DAT_142c48d68;

    float dx = b->m_fX - a->m_fX;
    float dy = b->m_fY - a->m_fY;
    float dz = b->m_fZ - a->m_fZ;
    return sqrtf(dx*dx + dy*dy + dz*dz);
}
}   // namespace f4m_140390df0

// @f4 0x140390e90
// BGSWorldLocation::GetModifiedDistance   bgsworldlocation.cpp:159
namespace f4m_140390ea0 {
struct BGSWorldLocation // src: PDB 1.10.155
{
    NiPoint3 Point;
    void* pSpace;
};

extern const float DAT_142c48d68;

// BGSWorldLocation::GetModifiedDistance  // src: PDB 1.10.155
float BGSWorldLocation_GetModifiedDistance(BGSWorldLocation* thisLocation,
                    const BGSWorldLocation* arWorldLocation,
                    const NiPoint3* arCoordMult)
{
    if (thisLocation->pSpace != arWorldLocation->pSpace)
        return DAT_142c48d68;

    float dx = (arWorldLocation->Point.x - thisLocation->Point.x) * arCoordMult->x;
    float dy = (arWorldLocation->Point.y - thisLocation->Point.y) * arCoordMult->y;
    float dz = (arWorldLocation->Point.z - thisLocation->Point.z) * arCoordMult->z;

    float dy2 = dy * dy;
    float dz2 = dz * dz;
    float dx2 = dx * dx;

    return sqrtf(dy2 + dx2 + dz2);
}
}   // namespace f4m_140390ea0
