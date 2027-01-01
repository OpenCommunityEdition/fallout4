#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141bfd8e0
// CaseNoZeros   nidistsegbox.cpp:215
namespace f4m_141bfd8f0 {
struct Vec3_141bfd8f0
{
    float x, y, z;
};

struct Shape_141bfd8f0
{
    char pad00[0x30];
    Vec3_141bfd8f0 origin;          // 0x30

    void CaseNoZeros_f(const Vec3_141bfd8f0* point, const Vec3_141bfd8f0* dir, void* a, void* b);
};

void Face_f(Shape_141bfd8f0* self, uint32_t i, uint32_t j, uint32_t k,
                   const Vec3_141bfd8f0* point, const Vec3_141bfd8f0* dir, Vec3_141bfd8f0* rel,
                   void* a, void* b);

void Shape_141bfd8f0::CaseNoZeros_f(const Vec3_141bfd8f0* point, const Vec3_141bfd8f0* dir, void* a, void* b)
{
    Vec3_141bfd8f0 v;
    v.x = point->x - origin.x;
    v.y = point->y - origin.y;
    v.z = point->z - origin.z;
    if (dir->y * v.x >= dir->x * v.y)
    {
        if (v.x * dir->z >= dir->x * v.z)
            Face_f(this, 0, 1, 2, point, dir, &v, a, b);
        else
            Face_f(this, 2, 0, 1, point, dir, &v, a, b);
    }
    else
    {
        if (v.y * dir->z >= dir->y * v.z)
            Face_f(this, 1, 2, 0, point, dir, &v, a, b);
        else
            Face_f(this, 2, 0, 1, point, dir, &v, a, b);
    }
}
}   // namespace f4m_141bfd8f0

// @f4 0x141bfdd60
// Case000   nidistsegbox.cpp:361
namespace f4m_141bfdd70 {
// An oriented box: centre, three unit axes and the half extent along each axis.
class NiBox {
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    float m_afExtent[3];
};

// Clamps a point given in box coordinates to the box, adding the squared distance it moved to rfSqrDistance.
// src: PC_PDB_2019 0x141bfdd70
void Case000(const NiBox& kBox, NiPoint3& rkPnt, float& rfSqrDistance)
{
    float fDelta;

    if (!(-kBox.m_afExtent[0] <= rkPnt.x)) {
        fDelta = rkPnt.x + kBox.m_afExtent[0];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.x = -kBox.m_afExtent[0];
    } else if (rkPnt.x > kBox.m_afExtent[0]) {
        fDelta = rkPnt.x - kBox.m_afExtent[0];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.x = kBox.m_afExtent[0];
    }

    if (!(-kBox.m_afExtent[1] <= rkPnt.y)) {
        fDelta = rkPnt.y + kBox.m_afExtent[1];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.y = -kBox.m_afExtent[1];
    } else if (rkPnt.y > kBox.m_afExtent[1]) {
        fDelta = rkPnt.y - kBox.m_afExtent[1];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.y = kBox.m_afExtent[1];
    }

    if (!(-kBox.m_afExtent[2] <= rkPnt.z)) {
        fDelta = rkPnt.z + kBox.m_afExtent[2];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.z = -kBox.m_afExtent[2];
    } else if (rkPnt.z > kBox.m_afExtent[2]) {
        fDelta = rkPnt.z - kBox.m_afExtent[2];
        rfSqrDistance += fDelta * fDelta;
        rkPnt.z = kBox.m_afExtent[2];
    }
}
}   // namespace f4m_141bfdd70
