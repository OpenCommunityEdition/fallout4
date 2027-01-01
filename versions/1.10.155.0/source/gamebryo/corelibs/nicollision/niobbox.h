#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiOBBRoot;
class NiOBBox;
class NiTransform;

class NiOBBox {
public:
    NiOBBox(NiOBBRoot * pRoot);
    NiPoint3 & GetCenter();
    NiPoint3 * GetBasis();
    float * GetExtent();
    const NiPoint3 & GetWorldCenter() const;
    const NiPoint3 * GetWorldBasis() const;
    const float * GetWorldExtent() const;
    void SetRoot(NiOBBRoot * pRoot);
    const NiOBBRoot * GetRoot() const;
    void Transform(const NiTransform & xform);
    int TestIntersection(const NiPoint3 & origin, const NiPoint3 & dir);
    int TestIntersection(const NiOBBox & box);
    int FindIntersection(const NiPoint3 & origin, const NiPoint3 & dir, float & t, NiPoint3 & normal);
    int FindIntersection(const NiOBBox & box, float & t, NiPoint3 & p);
    void ComputeNormal(const NiPoint3 & p, NiPoint3 & normal) const;
protected:
    NiPoint3 m_center;  // 0x0
    NiPoint3 m_basis[3];  // 0xc
    float m_extent[3];  // 0x30
    NiPoint3 m_wCenter;  // 0x3c
    NiPoint3 m_wBasis[3];  // 0x48
    float m_wExtent[3];  // 0x6c
    NiOBBRoot * m_pRoot;  // 0x78
};
