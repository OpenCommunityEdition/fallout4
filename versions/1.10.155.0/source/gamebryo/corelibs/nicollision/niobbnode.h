#pragma once
#include "gamebryo/corelibs/nicollision/nicollisiongroup.h"
#include "gamebryo/corelibs/nicollision/niobbox.h"

class NiAVObject;
class NiMatrix3;
class NiOBBNode;
class NiOBBRoot;
class NiPick;
class NiPoint3;
class NiTransform;

class NiOBBNode {
public:
    virtual ~NiOBBNode();
    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode * pTestNode, NiAVObject * pkObj0, NiAVObject * pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1);
    virtual int FindCollisions(NiOBBNode * pTestNode, NiAVObject * pkRoot0, NiAVObject * pkRoot1, NiAVObject * pkObj0, NiAVObject * pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1, bool & bCollision);
    virtual int FindIntersections(const NiPoint3 & origin, const NiPoint3 & dir, NiPick & pick, bool & bIntersects, NiAVObject * pObj, unsigned int uiChangeStamp);
protected:
    NiOBBNode();
public:
    NiOBBNode(NiOBBRoot * pRoot, unsigned short usTriangles, const unsigned short * pTriList, const NiPoint3 * pVertex, const NiPoint3 * pWVertex, int iBinSize);
    bool HasChildren();
    const NiOBBox & GetBox() const;
    NiOBBNode * GetLeft();
    NiOBBNode * GetRight();
    void Transform(const NiTransform & xform);
    void TransformBox(const NiTransform & xform);
    void SetChangeStamp(unsigned int uiChangeStamp);
    unsigned int GetChangeStamp() const;
protected:
    void CreateRecursive(NiOBBRoot * pRoot, const unsigned short * pTriList, const NiPoint3 * pVertex, const NiPoint3 * pWVertex, float * pArea, NiPoint3 * pCentroid, int i0, int i1, int * pISplit, int * pOSplit, int iBinSize);
    void ComputeOBB(NiOBBRoot * pRoot, const unsigned short * pTriList, const NiPoint3 * pVertex, float * pArea, NiPoint3 * pCentroid, int i0, int i1, int * pISplit);
    NiMatrix3 ComputeCovarianceAndMean(const unsigned short * pTriList, const NiPoint3 * pVertex, float * pArea, NiPoint3 * pCentroid, int i0, int i1, int * pISplit);
    void DivideTriangles(NiPoint3 * pCentroid, int i0, int i1, int * pISplit, int & j0, int & j1, int * pOSplit);
    int CollisionCallback(NiCollisionGroup::Intersect & intr);
    int BoxBoxCollision(NiOBBNode * pTestNode, NiAVObject * pkRoot0, NiAVObject * pkRoot1, NiAVObject * pkObj0, NiAVObject * pkObj1, bool & bCollision);
    NiOBBox m_box;  // 0x8
    NiOBBNode * m_pLeft;  // 0x88
    NiOBBNode * m_pRight;  // 0x90
    unsigned int m_uiChangeStamp;  // 0x98
};
