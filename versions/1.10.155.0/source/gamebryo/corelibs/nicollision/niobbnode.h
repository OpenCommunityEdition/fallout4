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
    virtual bool IsLeaf() { return false; }
    virtual bool TestCollision(NiOBBNode *pTestNode, NiAVObject *pkObj0, NiAVObject *pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1);
    virtual int FindCollisions(NiOBBNode *pTestNode, NiAVObject *pkRoot0, NiAVObject *pkRoot1, NiAVObject *pkObj0, NiAVObject *pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1, bool &bCollision);
    virtual int FindIntersections(const NiPoint3 &origin, const NiPoint3 &dir, NiPick &pick, bool &bIntersects, NiAVObject *pObj, unsigned int uiChangeStamp);
protected:
    NiOBBNode();
public:
    NiOBBNode(NiOBBRoot *pRoot, unsigned short usTriangles, const unsigned short *pTriList, const NiPoint3 *pVertex, const NiPoint3 *pWVertex, int iBinSize);
    bool HasChildren() { return m_pLeft != 0 || m_pRight != 0; }
    const NiOBBox &GetBox() const { return m_box; }
    NiOBBNode *GetLeft() { return m_pLeft; }
    NiOBBNode *GetRight() { return m_pRight; }
    void Transform(const NiTransform &xform);
    void TransformBox(const NiTransform &xform) { m_box.Transform(xform); }
    void SetChangeStamp(unsigned int uiChangeStamp) { m_uiChangeStamp = uiChangeStamp; }
    unsigned int GetChangeStamp() const { return m_uiChangeStamp; }
protected:
    void CreateRecursive(NiOBBRoot *pRoot, const unsigned short *pTriList, const NiPoint3 *pVertex, const NiPoint3 *pWVertex, float *pArea, NiPoint3 *pCentroid, int i0, int i1, int *pISplit, int *pOSplit, int iBinSize);
    void ComputeOBB(NiOBBRoot *pRoot, const unsigned short *pTriList, const NiPoint3 *pVertex, float *pArea, NiPoint3 *pCentroid, int i0, int i1, int *pISplit);
    NiMatrix3 ComputeCovarianceAndMean(const unsigned short *pTriList, const NiPoint3 *pVertex, float *pArea, NiPoint3 *pCentroid, int i0, int i1, int *pISplit);
    void DivideTriangles(NiPoint3 *pCentroid, int i0, int i1, int *pISplit, int &j0, int &j1, int *pOSplit);
    int CollisionCallback(NiCollisionGroup::Intersect &intr);
    int BoxBoxCollision(NiOBBNode *pTestNode, NiAVObject *pkRoot0, NiAVObject *pkRoot1, NiAVObject *pkObj0, NiAVObject *pkObj1, bool &bCollision);
    NiOBBox m_box;
    NiOBBNode *m_pLeft;
    NiOBBNode *m_pRight;
    unsigned int m_uiChangeStamp;
};

#include "gamebryo/corelibs/nicollision/niobbnode.inl"
