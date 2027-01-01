#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x141cacf00
// BSMultiBoundOBB::CheckBound   bsmultiboundobb.cpp:239
namespace f4m_141cacf10 {
struct BoundPoint
{
    float x, y, z;
    BoundPoint(const BoundPoint& p) : x(p.x), y(p.y), z(p.z) {}
};

struct BoundAxis
{
    float x, y, z, w;
    BoundAxis(const BoundAxis& a) : x(a.x), y(a.y), z(a.z), w(a.w) {}
};

struct BoundingSphere
{
    BoundPoint center;
    float radius;
};

struct BSMultiBoundOBB
{
    unsigned char shapeBase[32];
    BoundPoint center;
    float centerW;
    float halfExtent[4];
    BoundAxis axis[3];
    int BSMultiBoundOBB_CheckBound(const BoundingSphere& sphere) const;
};

int BSMultiBoundOBB::BSMultiBoundOBB_CheckBound(const BoundingSphere& sphere) const
{
    bool contained = true;
    bool overlaps = true;
    const BoundPoint& boxCenter = this->center;
    const float radius = sphere.radius;
    const BoundPoint sphereCenter = sphere.center;
    const float& extentX = this->halfExtent[0];
    {
        const BoundAxis normal = this->axis[0];
        const float projected = sphereCenter.x * normal.x + normal.y * sphereCenter.y + sphereCenter.z * normal.z;
        const float plane = boxCenter.x * normal.x + normal.y * boxCenter.y + boxCenter.z * normal.z;
        const float distance = fabsf(projected - plane);
        if (contained)
            contained &= !(distance - (extentX - radius) > 0.0f);
        overlaps &= !(distance - (extentX + radius) > 0.0f);
    }
    const float& extentY = this->halfExtent[1];
    if (contained || overlaps) {
        const BoundAxis normal = this->axis[1];
        const float projected = sphereCenter.x * normal.x + sphereCenter.y * normal.y + sphereCenter.z * normal.z;
        const float plane = boxCenter.x * normal.x + boxCenter.y * normal.y + boxCenter.z * normal.z;
        const float distance = fabsf(projected - plane);
        if (contained)
            contained &= !(distance - (extentY - radius) > 0.0f);
        overlaps &= !(distance - (extentY + radius) > 0.0f);

        const float& extentZ = this->halfExtent[2];
        if (contained || overlaps) {
            const BoundAxis normal = this->axis[2];
            const float projected = sphereCenter.x * normal.x + sphereCenter.y * normal.y + sphereCenter.z * normal.z;
            const float plane = boxCenter.x * normal.x + boxCenter.y * normal.y + boxCenter.z * normal.z;
            const float distance = fabsf(projected - plane);
            if (contained)
                contained &= !(distance - (extentZ - radius) > 0.0f);
            overlaps &= !(distance - (extentZ + radius) > 0.0f);
            if (contained)
                return 2;
        }
    }
    return overlaps ? 1 : 0;
}
}   // namespace f4m_141cacf10

// @f4 0x141cad6c0
// BSMultiBoundOBB::CompletelyWithinFrustum   bsmultiboundobb.cpp:448
namespace f4m_141cad6d0 {
// src: modding community (NiPlane: normal and constant)
struct NiPlane {
    NiPoint3 normal;
    float constant;
};

// src: modding community (Gamebryo NiFrustumPlanes: six culling planes and a bit mask of the active ones)
struct NiFrustumPlanes {
    NiPlane planes[6];      // 00
    uint32_t activePlanes;  // 60
};

// src: reasoned. The dot product of two points (the engine's NiPoint3 operator*, inlined).
inline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

class BSMultiBoundOBB;

void BSMultiBoundOBB_GetVertices(BSMultiBoundOBB* box, NiPoint3* corners);  // the box's eight corners

// src: RTTI (slot 45 of BSMultiBoundOBB's vtable) and a reasoned name. True when all eight corners of the box lie in
// front of every active frustum plane.
bool CompletelyWithinFrustum(BSMultiBoundOBB* box, const NiFrustumPlanes& frustum)
{
    NiPoint3 corners[8];
    BSMultiBoundOBB_GetVertices(box, corners);
    for (int i = 0; i < 6; ++i) {
        if (frustum.activePlanes & (1 << i)) {
            const NiPlane& plane = frustum.planes[i];
            for (int j = 0; j < 8; ++j) {
                if (Dot(plane.normal, corners[j]) - plane.constant < 0.0f) {
                    return false;
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_141cad6d0

// @f4 0x141cad870
// BSMultiBoundOBB::GetPointWithin   bsmultiboundobb.cpp:557
namespace f4m_141cad880 {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;

    NiPlane();

};

class BSMultiBoundShape : public NiObject
{
public:
    uint32_t kCullResult;    // BSMultiBoundShape::BSMBCullResult
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    NiPoint3A Center;        // name guessed
    NiPoint3A HalfExtents;   // name guessed
};

class BSMultiBoundOBB : public BSMultiBoundAABB
{
public:
    virtual bool GetPointWithin(const NiPoint3& aPoint) const;

    NiMatrix3 Axis;
};

// src: PC_PDB_2019 0x141cad880
bool BSMultiBoundOBB::GetPointWithin(const NiPoint3& aPoint) const
{
    NiPlane kobbplane[3];
    for (int i = 0; i < 3; ++i)
    {
        kobbplane[i].m_kNormal = NiPoint3(Axis.m_pEntry[i].x, Axis.m_pEntry[i].y, Axis.m_pEntry[i].z);
        kobbplane[i].m_fConstant = kobbplane[i].m_kNormal * Center;
    }

    if (fabsf(kobbplane[0].m_kNormal * aPoint - kobbplane[0].m_fConstant) - HalfExtents.x > 0.01f)
        return false;
    if (fabsf(kobbplane[1].m_kNormal * aPoint - kobbplane[1].m_fConstant) - HalfExtents.y > 0.01f)
        return false;
    if (fabsf(kobbplane[2].m_kNormal * aPoint - kobbplane[2].m_fConstant) - HalfExtents.z > 0.01f)
        return false;
    return true;
}
}   // namespace f4m_141cad880
