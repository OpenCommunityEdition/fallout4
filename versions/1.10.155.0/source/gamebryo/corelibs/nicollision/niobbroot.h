#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"

class NiAVObject;
class NiOBBNode;
class NiOBBRoot;
class NiPick;

class NiOBBRoot {
public:
    virtual ~NiOBBRoot();
    virtual bool TestCollision(NiOBBRoot * pTestRoot, NiAVObject * pThisObj, NiAVObject * pOtherObj, int iMaxDepth, int iTestMaxDepth);
    virtual int FindCollisions(NiOBBRoot * pTestRoot, NiAVObject * pThisRoot, NiAVObject * pOtherRoot, NiAVObject * pThisObj, NiAVObject * pOtherObj, int iMaxDepth, int iTestMaxDepth, bool & bCollision);
    virtual int FindIntersections(const NiPoint3 & origin, const NiPoint3 & dir, NiPick & pick, bool & bIntersects, NiAVObject * pObj, unsigned int uiChangeStamp);
    NiOBBRoot(unsigned short usTriangles, const unsigned short * pTriList, const NiPoint3 * pVertex, const NiPoint3 * pWVertex, int iBinSize);
    NiOBBNode * GetOBBTree();
    void SetDeltaTime(float fDeltaTime);
    float GetDeltaTime() const;
    void SetVelocity(const NiPoint3 & velocity);
    const NiPoint3 & GetVelocity() const;
    void Transform(const NiTransform & xform);
    void SetChangeStamp(unsigned int);
    unsigned int GetChangeStamp() const;
protected:
    float m_fDeltaTime;  // 0x8
    NiOBBNode * m_pTree;  // 0x10
    bool m_bTransformChanged;  // 0x18
    NiPoint3 m_velocity;  // 0x1c
    NiTransform m_xform;  // 0x30
    unsigned int m_uiChangeStamp;  // 0x70
};
