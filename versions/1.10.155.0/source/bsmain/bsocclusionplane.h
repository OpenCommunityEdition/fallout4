#pragma once
#include "bsmain/bsocclusionshape.h"
#include "gamebryo/corelibs/nimain/nifrustumplanes.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSOcclusionPlane;
class NiBound;
class NiCloningProcess;
class NiMatrix3;
class NiObject;
class NiRTTI;

class BSOcclusionPlane : public BSOcclusionShape {
public:
    enum BSOP_LINK {
        BSOP_LINK_XNEG,
        BSOP_LINK_XPOS,
        BSOP_LINK_ZNEG,
        BSOP_LINK_ZPOS,
        BSOP_LINK_COUNT,
    };
    enum BSOP_LINKTYPE {
        BSOP_LINKTYPE_NONE,
        BSOP_LINKTYPE_PARENT,
        BSOP_LINKTYPE_CHILD,
    };
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
#ifdef BETAVERSION
    virtual void MakeDebugGeom(const NiPoint3 &akViewPoint, NiNode *apParentNode, const NiColorA &akBaseColor, bool abWithinFrustum);
    virtual unsigned int GetDebugGeomLineSize();
    virtual unsigned int GetDebugGeomShapeSize();
#endif
    void CopyMembers(BSOcclusionPlane *pDest, NiCloningProcess &arProcess);
    BSOcclusionPlane(const NiPoint3 &arCenter, const NiPoint2 &arHalfExtents, const NiMatrix3 &arRotation);
    BSOcclusionPlane();
    const NiPoint2 & QHalfExtents() const { return kHalfExtents; }
    bool QTwoSided() const;
    void SetHalfExtents(const NiPoint2 &arHalfExtents) {
        kHalfExtents = arHalfExtents;
        bDirtyVertices = true;
    }
    void SetTwoSided(const bool);
    void UpdateVertices();
    void GetVertices(NiPoint3 *apPoints);
    void GetAdjustedVertices(NiPoint3 *apPoints, const NiPoint3 &aAdjust);
    void UpdateFrustumPlanes(const NiPoint3 &akViewPoint);
    const NiFrustumPlanes &GetFrustumPlanes(const NiPoint3 &akViewPoint);
    void GetFrustumPlanes(const NiPoint3 &akViewPoint, NiFrustumPlanes &akPlanes);
    const NiFrustumPlanes & QCachedPlanes() const { return kCachedPlanes; }
    bool WithinFrustum(const NiFrustumPlanes &aPlanes, bool abViewHitPlane, const NiPoint3 &akViewIntersection);
    bool WithinAdjustedFrustum(const NiPoint3 &aViewPos);
    bool WithinFrustumFullTest(const NiFrustumPlanes &aPlanes);
    bool CompletelyWithinFrustum(const NiFrustumPlanes &aPlanes);
    bool WithinFrustumDistFirst(const NiFrustumPlanes &aPlanes, const NiPoint3 &aViewPos);
    bool TestIntersection(const NiBound &aBound);
    bool ViewerOnCorrectSide(const NiPoint3 &akViewPoint);
    void SetLinkedPlane(BSOcclusionPlane::BSOP_LINK akConnection, BSOcclusionPlane *apPlane) { pLinkedPlanes[akConnection] = apPlane; }
    BSOcclusionPlane *GetLinkedPlane(BSOcclusionPlane::BSOP_LINK akConnection) { return pLinkedPlanes[akConnection]; }
    BSOcclusionPlane::BSOP_LINKTYPE GetJoinedPlaneType();
    BSOcclusionPlane::BSOP_LINK GetChildSide() { return pLinkedPlanes[1] != 0 ? BSOP_LINK_XPOS : BSOP_LINK_ZPOS; }
    BSOcclusionPlane::BSOP_LINK GetParentSide() { return pLinkedPlanes[0] != 0 ? BSOP_LINK_XNEG : BSOP_LINK_ZNEG; }
    int QEdgeVisibleState() {
        return ((!bDisabledPlanes[3] + !bDisabledPlanes[3] | !bDisabledPlanes[2]) + (!bDisabledPlanes[3] + !bDisabledPlanes[3] | !bDisabledPlanes[2]) | !bDisabledPlanes[1]) * 2 | !bDisabledPlanes[0];
    }
    virtual bool GetIsPlane();
    virtual bool GetIsBox();
    static const NiRTTI ms_RTTI;
    static const int BSOP_EDGE_ALLVIS;
protected:
    NiPoint2 kHalfExtents;
    NiFrustumPlanes kCachedPlanes;
    NiPoint3 kCachedVertices[4];
    bool bDisabledPlanes[4];
    bool bTwoSided;
    BSOcclusionPlane *pLinkedPlanes[4];
};
