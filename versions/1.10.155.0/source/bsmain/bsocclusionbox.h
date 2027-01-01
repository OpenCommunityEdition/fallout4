#pragma once
#include "bsmain/bsocclusionshape.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSMultiBoundShape;
class BSOcclusionBox;
class NiCamera;
class NiCloningProcess;
class NiMatrix3;
class NiObject;
class NiPoint3;
class NiRTTI;

class BSOcclusionBox : public BSOcclusionShape {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(BSOcclusionBox *pDest, NiCloningProcess &arProcess);
    BSOcclusionBox(const NiPoint3 &arCenter, const NiPoint3 &arHalfExtents, const NiMatrix3 &arRotation);
    BSOcclusionBox();
    virtual ~BSOcclusionBox() { delete pMBShape; }
#ifdef BETAVERSION
    virtual void MakeDebugGeom(const NiPoint3 &, NiNode *, const NiColorA &, bool);
    virtual unsigned int GetDebugGeomLineSize();
    virtual unsigned int GetDebugGeomShapeSize();
#endif
    const NiPoint3 &QHalfExtents() const;
    void SetHalfExtents(const NiPoint3 &arHalfExtents) {
        kHalfExtents = arHalfExtents;
        bDirtyVertices = true;
    }
    void UpdateVertices();
    void GetVertices(NiPoint3 *apPoints);
    bool UpdateFrustumPlanes(const NiCamera &aCamera);
    const NiFrustumPlanes &GetFrustumPlanes(unsigned int auiPlane) {
        if (auiPlane == 0)
            return *kCachedPlanes;
        return kCachedPlanes[1];
    }
    bool GetFrustumPlanes(const NiCamera &aCamera, NiFrustumPlanes &akPlanes0, NiFrustumPlanes &akPlanes1);
    const NiFrustumPlanes &QCachedPlanes(unsigned int auiIndex) { return kCachedPlanes[auiIndex]; }
    bool WithinFrustum(const NiCamera &aCamera, const NiFrustumPlanes &aPlanes);
    bool WithinFrustumFullTest(const NiCamera &aCamera, const NiFrustumPlanes &aPlanes);
    bool CompletelyWithinFrustum(const NiFrustumPlanes &aPlanes);
    bool UpdateForViewPlanes(const NiPoint3 &aViewPos);
    int QEdgeVisibleState();
    virtual bool GetIsPlane();
    virtual bool GetIsBox();
    BSMultiBoundShape * QMBShape() const { return pMBShape; }
    static const NiRTTI ms_RTTI;
    static const int BSOP_EDGE_ALLVIS;
protected:
    static const unsigned int kConn[12][2];
    static const unsigned int kTriangles[6][2][3];
    NiPoint3A kHalfExtents;
    NiFrustumPlanes kCachedPlanes[2];
    NiPoint3A kCachedVertices[8];
    BSMultiBoundShape *pMBShape;
    bool bDisabledPlanes[12];
    int iSecondaryFacePlanes[6];
    unsigned int uiHullIndex[8];
    unsigned int uiHullLength;
};
