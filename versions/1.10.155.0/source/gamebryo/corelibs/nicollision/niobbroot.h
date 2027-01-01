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
    virtual bool TestCollision(NiOBBRoot *pTestRoot, NiAVObject *pThisObj, NiAVObject *pOtherObj, int iMaxDepth, int iTestMaxDepth);
    virtual int FindCollisions(NiOBBRoot *pTestRoot, NiAVObject *pThisRoot, NiAVObject *pOtherRoot, NiAVObject *pThisObj, NiAVObject *pOtherObj, int iMaxDepth, int iTestMaxDepth, bool &bCollision);
    virtual int FindIntersections(const NiPoint3 &origin, const NiPoint3 &dir, NiPick &pick, bool &bIntersects, NiAVObject *pObj, unsigned int uiChangeStamp);
    NiOBBRoot(unsigned short usTriangles, const unsigned short *pTriList, const NiPoint3 *pVertex, const NiPoint3 *pWVertex, int iBinSize);
    NiOBBNode *GetOBBTree();
    void SetDeltaTime(float fDeltaTime) { m_fDeltaTime = fDeltaTime; }
    float GetDeltaTime() const { return m_fDeltaTime; }
    void SetVelocity(const NiPoint3 &velocity) {
        m_velocity.x = velocity.x;
        m_velocity.y = velocity.y;
        m_velocity.z = velocity.z;
    }
    const NiPoint3 &GetVelocity() const { return m_velocity; }
    void Transform(const NiTransform &xform);
    void SetChangeStamp(unsigned int);
    unsigned int GetChangeStamp() const;
protected:
    float m_fDeltaTime;
    NiOBBNode *m_pTree;
    bool m_bTransformChanged;
    NiPoint3 m_velocity;
    NiTransform m_xform;
    unsigned int m_uiChangeStamp;
};

#include "gamebryo/corelibs/nicollision/niobbroot.inl"
