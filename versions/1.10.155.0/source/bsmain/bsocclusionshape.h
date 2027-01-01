#pragma once
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSOcclusionShape;
class NiCloningProcess;
class NiFrustumPlanes;
class NiPlane;
class NiPoint3;
class NiRTTI;

class BSOcclusionShape : public NiObject {
public:
#ifdef BETAVERSION
    virtual void MakeDebugGeom(const NiPoint3 &, NiNode *, const NiColorA &, bool) = 0;
    virtual unsigned int GetDebugGeomLineSize() = 0;
    virtual unsigned int GetDebugGeomShapeSize() = 0;
#endif
    virtual bool GetIsPlane() = 0;
    virtual bool GetIsBox() = 0;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSOcclusionShape *, NiCloningProcess &);
    static void *operator new(unsigned __int64, void *);
    static void *operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void *ptr);
    BSOcclusionShape(const NiPoint3 &arCenter, const NiMatrix3 &arRotation);
    BSOcclusionShape();
    const NiPoint3 &QCenter() const { return kCenter; }
    const NiMatrix3 QRotation() const;
    void SetCenter(const NiPoint3 &arCenter) {
        kCenter = arCenter;
        bDirtyVertices = true;
    }
    void SetRotation(const NiMatrix3 &arRotation);
    BSMultiBoundShape::BSMBCullResult QCullResult() { return kCullResult; }
    void SetCullResult(BSMultiBoundShape::BSMBCullResult kcullres) { kCullResult = kcullres; }
    void ResetCullResult() { kCullResult = BSMultiBoundShape::BS_CULL_UNTESTED; }
    static bool TestLineSegment(NiPoint3 &akPoint0, NiPoint3 &akPoint1, const NiPlane &akPlane0, const NiPlane &akPlane1, const NiPlane &akPlane2);
    static bool TestLineSegmentAllPlanes(NiPoint3 &akPoint0, NiPoint3 &akPoint1, const NiPlane &akPlane0, const NiFrustumPlanes &akPlanes);
    static bool TestQuadVisible(const NiFrustumPlanes &aViewPlanes, NiPoint3 *apQuadPoints, bool *apEdgeDisabled);
    static void SetAdjustedViewPlanes(const NiFrustumPlanes &aViewPlanes, const NiPoint3 &aViewPos);
    static const NiFrustumPlanes & QAdjustedViewPlanes() { return kAdjustedViewPlanes; }
    static const NiRTTI ms_RTTI;
protected:
    static NiFrustumPlanes kAdjustedViewPlanes;
    NiPoint3A kCenter;
    NiMatrix3 kRotation;
    BSMultiBoundShape::BSMBCullResult kCullResult;
    bool bDirtyVertices;
};
