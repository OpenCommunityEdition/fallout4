#pragma once
#include "gamebryo/corelibs/nicollision/niobbnode.h"

class NiAVObject;
class NiOBBLeaf;
class NiOBBRoot;
class NiPick;
class NiPoint3;

class NiOBBLeaf : public NiOBBNode {
public:
    NiOBBLeaf(NiOBBRoot * pRoot, const unsigned short * pTriList, const NiPoint3 * pVertex, const NiPoint3 * pWVertex, unsigned short usTriangle);
    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode * pTestNode, NiAVObject * pkObj0, NiAVObject * pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1);
    virtual int FindCollisions(NiOBBNode * pTestNode, NiAVObject * pkRoot0, NiAVObject * pkRoot1, NiAVObject * pkObj0, NiAVObject * pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1, bool & bCollision);
    virtual int FindIntersections(const NiPoint3 & origin, const NiPoint3 & dir, NiPick & pick, bool & bIntersects, NiAVObject * pObj, unsigned int uiChangeStamp);
protected:
    static void ComputeBarycenter(const NiPoint3 & v0, const NiPoint3 & v1, const NiPoint3 & v2, const NiPoint3 & p, float * pCenter);
    static int TentativeCollision(float fDT, const NiPoint3 & N, float fC, const NiPoint3 & V, const NiPoint3 & q0, const NiPoint3 & q1, float & fT0, NiPoint3 & p0, float & fT1, NiPoint3 & p1);
    static int TestEdgeTri(const NiPoint3 & edge0, const NiPoint3 & edge1, const NiPoint3 ** pVer, const NiPoint3 & N, float fC, const NiPoint3 & V, float fDT, float & fTMin, NiPoint3 & pmin);
    static int FindIntersection(NiOBBLeaf * pLeaf0, NiOBBLeaf * pLeaf1, float & fT, NiPoint3 & p);
    static int FindIntersection(const NiPoint3 ** pVer0, const NiPoint3 ** pVer1, const NiPoint3 & V, float fDT, float & fTMin, NiPoint3 & pmin);
    int FaceFaceCollision(NiOBBLeaf * pTestLeaf, NiAVObject * pkRoot0, NiAVObject * pkRoot1, NiAVObject * pkObj0, NiAVObject * pkObj1, bool & bCollision);
    const NiPoint3 * m_pWorldVertex[3];  // 0xa0
};
