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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSMultiBoundCapsule * pDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & arStream);
    virtual void LinkObject(NiStream & arStream);
    virtual bool RegisterStreamables(NiStream & arStream);
    virtual void SaveBinary(NiStream & arStream);
    virtual bool IsEqual(NiObject * apObject);
    static NiObject * CreateObject();
    BSMultiBoundCapsule(const NiPoint3 &, const NiPoint3 &, float);
    BSMultiBoundCapsule();
    virtual BSMultiBoundShape::BSMBShapeType QType() const;
    const NiPoint3 & QPointA() const;
    const NiPoint3 & QPointB() const;
    float QRadius() const;
    void SetPointA(const NiPoint3 & arPointA);
    void SetPointB(const NiPoint3 & arPointB);
    void SetRadius(float afRadius);
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const BSMultiBound & aTargetBound) const;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound & aTargetBound) const;
    virtual bool WithinFrustum(const NiFrustumPlanes &) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes &) const;
    virtual void GetNiBound(NiBound &) const;
    virtual float QMultiBoundRadius() const;
    static const NiRTTI ms_RTTI;
protected:
    NiPoint3 PointA;  // 0x18
    NiPoint3 PointB;  // 0x24
    float Radius;  // 0x30
};
