#pragma once
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSMultiBound;
class BSMultiBoundSphere;
class NiBound;
class NiCloningProcess;
class NiFrustumPlanes;
class NiObject;
class NiRTTI;
class NiStream;
class NiTransform;

class BSMultiBoundSphere : public BSMultiBoundShape {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(BSMultiBoundSphere *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    BSMultiBoundSphere(const NiPoint3 &arCenter, float afRadius) : Center(arCenter), Radius(afRadius) {}
    BSMultiBoundSphere();
    virtual BSMultiBoundShape::BSMBShapeType QType() const;
    const NiPoint3 & QCenter() const { return Center; }
    const float QRadius() const { return Radius; }
    virtual void SetCenter(const NiPoint3 &arCenter);
    void SetRadius(float afRadius) { Radius = afRadius; }
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const BSMultiBound &aTargetBound) const;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound &aTargetBound) const;
    virtual bool WithinFrustum(const NiFrustumPlanes &aPlanes) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes &aPlanes) const;
    virtual void GetNiBound(NiBound &aBound) const;
#ifdef BETAVERSION
    virtual void MakeDebugGeom(NiNode *, const NiColorA &) const;
    virtual int QDebugGeomLineSize() const;
    virtual int QDebugGeomShapeSize() const;
#endif
    virtual float QMultiBoundRadius() const { return Radius; }
    virtual bool GetPointWithin(const NiPoint3 &aPoint) const;
    virtual bool MoveToWorld(const NiTransform &akWorld);
    static const NiRTTI ms_RTTI;
protected:
    NiPoint3 Center;
    float Radius;
};
