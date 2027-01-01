#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"

class BSMultiBound;
class BSMultiBoundShape;
class BSOcclusionShape;
class NiBound;
class NiCloningProcess;
class NiColorA;
class NiCullingProcess;
class NiFrustumPlanes;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTransform;

class BSMultiBoundShape : public NiObject {
public:
    enum BSMBShapeType {
        BS_SHAPE_INVALID,
        BS_SHAPE_AABB,
        BS_SHAPE_OBB,
        BS_SHAPE_SPHERE,
        BS_SHAPE_CAPSULE,
    };
    enum BSMBIntersectResult {
        BS_INTERSECT_NONE,
        BS_INTERSECT_PARTIAL,
        BS_INTERSECT_CONTAINSTARGET,
    };
    enum BSMBCullResult {
        BS_CULL_UNTESTED,
        BS_CULL_VISIBLE,
        BS_CULL_CULLED,
        BS_CULL_OCCLUDED,
    };
    virtual BSMultiBoundShape::BSMBShapeType QType() const = 0;
    virtual float QMultiBoundRadius() const = 0;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound &) const = 0;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const BSMultiBound &) const = 0;
    virtual bool WithinFrustum(const NiFrustumPlanes &) const = 0;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes &) const = 0;
    virtual void GetNiBound(NiBound &) const = 0;
#ifdef BETAVERSION
    virtual void MakeDebugGeom(NiNode *, const NiColorA &) const = 0;
    virtual int QDebugGeomLineSize() const = 0;
    virtual int QDebugGeomShapeSize() const = 0;
#endif
    virtual bool GetPointWithin(const NiPoint3 &) const;
    virtual void SetCenter(const NiPoint3 &);
    virtual bool MoveToWorld(const NiTransform &akWorld);
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    virtual NiObject *CreateClone(NiCloningProcess &);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    void CopyMembers(BSMultiBoundShape *pDest, NiCloningProcess &arCloneData);
    BSMultiBoundShape();
    BSMultiBoundShape::BSMBCullResult QCullResult() const { return kCullResult; }
    void SetCullResult(BSMultiBoundShape::BSMBCullResult kcullres) { kCullResult = kcullres; }
    void ResetCullResult() { kCullResult = BS_CULL_UNTESTED; }
    bool VisibleAgainstActiveOccluders(const NiPoint3 &akViewPoint, NiCullingProcess &akCuller, BSOcclusionShape *apOccluder);
    static const NiRTTI ms_RTTI;
    static NiColorA DebugVisColors[4];
protected:
    BSMultiBoundShape::BSMBCullResult kCullResult;
};
