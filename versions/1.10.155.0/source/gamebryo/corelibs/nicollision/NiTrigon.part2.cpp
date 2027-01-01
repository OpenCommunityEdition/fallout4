#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141bfed50
// NiTrigon::GetNormal   nitrigon.cpp:27
namespace f4m_141bfed60 {
struct TrianglePoint
{
    float x;
    float y;
    float z;

    TrianglePoint()
    {}
    TrianglePoint(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ)
    {}

    TrianglePoint Cross(const TrianglePoint& pt) const
    {
        return TrianglePoint(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
    }
    void NiPoint3_Unitize();
};

struct Triangle
{
    int unk00;
    int unk04;
    int unk08;
    TrianglePoint m_kEdgeA;
    TrianglePoint m_kEdgeB;

    TrianglePoint GetNormal() const;
};

// Computes the cross product of m_kEdgeA and m_kEdgeB, normalizes it, and returns the resulting vector.
// src: New Vegas NiTrigon normal calculation twin.
TrianglePoint Triangle::GetNormal() const
{
    TrianglePoint kNormal = m_kEdgeA.Cross(m_kEdgeB);
    kNormal.NiPoint3_Unitize();
    return kNormal;
}
}   // namespace f4m_141bfed60
