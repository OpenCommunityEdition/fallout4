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
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSOcclusionBox * pDest, NiCloningProcess & arProcess);
    BSOcclusionBox(const NiPoint3 & arCenter, const NiPoint3 & arHalfExtents, const NiMatrix3 & arRotation);
    BSOcclusionBox();
    virtual ~BSOcclusionBox();
    const NiPoint3 & QHalfExtents() const;
    void SetHalfExtents(const NiPoint3 & arHalfExtents);
    void UpdateVertices();
    void GetVertices(NiPoint3 * apPoints);
    bool UpdateFrustumPlanes(const NiCamera & aCamera);
    const NiFrustumPlanes & GetFrustumPlanes(unsigned int auiPlane);
    bool GetFrustumPlanes(const NiCamera & aCamera, NiFrustumPlanes & akPlanes0, NiFrustumPlanes & akPlanes1);
    const NiFrustumPlanes & QCachedPlanes(unsigned int auiIndex);
    bool WithinFrustum(const NiCamera & aCamera, const NiFrustumPlanes & aPlanes);
    bool WithinFrustumFullTest(const NiCamera & aCamera, const NiFrustumPlanes & aPlanes);
    bool CompletelyWithinFrustum(const NiFrustumPlanes & aPlanes);
    bool UpdateForViewPlanes(const NiPoint3 & aViewPos);
    int QEdgeVisibleState();
    virtual bool GetIsPlane();
    virtual bool GetIsBox();
    BSMultiBoundShape * QMBShape() const { return pMBShape; }
    static const NiRTTI ms_RTTI;
    static const int BSOP_EDGE_ALLVIS;
protected:
    static const unsigned int kConn[12][2];
    static const unsigned int kTriangles[6][2][3];
    NiPoint3A kHalfExtents;  // 0x60
    NiFrustumPlanes kCachedPlanes[2];  // 0x70
    NiPoint3A kCachedVertices[8];  // 0x150
    BSMultiBoundShape * pMBShape;  // 0x1d0
    bool bDisabledPlanes[12];  // 0x1d8
    int iSecondaryFacePlanes[6];  // 0x1e4
    unsigned int uiHullIndex[8];  // 0x1fc
    unsigned int uiHullLength;  // 0x21c
};
