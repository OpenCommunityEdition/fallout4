#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include <string.h>

class NiOBBRoot;
class NiOBBox;
class NiTransform;

class NiOBBox {
public:
    NiOBBox(NiOBBRoot *pRoot);
    NiPoint3 &GetCenter() { return m_center; }
    NiPoint3 *GetBasis() { return m_basis; }
    float *GetExtent() { return m_extent; }
    const NiPoint3 &GetWorldCenter() const { return m_wCenter; }
    const NiPoint3 *GetWorldBasis() const { return m_wBasis; }
    const float *GetWorldExtent() const { return m_wExtent; }
    void SetRoot(NiOBBRoot *pRoot) { m_pRoot = pRoot; }
    const NiOBBRoot *GetRoot() const;
    void Transform(const NiTransform &xform);
    int TestIntersection(const NiPoint3 &origin, const NiPoint3 &dir);
    int TestIntersection(const NiOBBox &box);
    int FindIntersection(const NiPoint3 &origin, const NiPoint3 &dir, float &t, NiPoint3 &normal);
    int FindIntersection(const NiOBBox &box, float &t, NiPoint3 &p);
    void ComputeNormal(const NiPoint3 &p, NiPoint3 &normal) const;
protected:
    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot *m_pRoot;
};

#include "gamebryo/corelibs/nicollision/niobbox.inl"
