#pragma once
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSMultiBound;
class BSMultiBoundCapsule;
class NiBound;
class NiCloningProcess;
class NiFrustumPlanes;
class NiObject;
class NiRTTI;
class NiStream;

class BSMultiBoundCapsule : public BSMultiBoundShape {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(BSMultiBoundCapsule *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    BSMultiBoundCapsule(const NiPoint3 &, const NiPoint3 &, float);
    BSMultiBoundCapsule();
    virtual BSMultiBoundShape::BSMBShapeType QType() const;
    const NiPoint3 & QPointA() const { return PointA; }
    const NiPoint3 & QPointB() const { return PointB; }
    float QRadius() const { return Radius; }
    void SetPointA(const NiPoint3 &arPointA) {
        PointA.x = arPointA.x;
        PointA.y = arPointA.y;
        PointA.z = arPointA.z;
    }
    void SetPointB(const NiPoint3 &arPointB) {
        PointB.x = arPointB.x;
        PointB.y = arPointB.y;
        PointB.z = arPointB.z;
    }
    void SetRadius(float afRadius) { Radius = afRadius; }
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const BSMultiBound &aTargetBound) const;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound &aTargetBound) const;
    virtual bool WithinFrustum(const NiFrustumPlanes &) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes &) const;
    virtual void GetNiBound(NiBound &) const;
#ifdef BETAVERSION
    virtual void MakeDebugGeom(NiNode *, const NiColorA &) const;
    virtual int QDebugGeomLineSize() const;
    virtual int QDebugGeomShapeSize() const;
#endif
    virtual float QMultiBoundRadius() const { return Radius; }
    static const NiRTTI ms_RTTI;
protected:
    NiPoint3 PointA;
    NiPoint3 PointB;
    float Radius;
};
