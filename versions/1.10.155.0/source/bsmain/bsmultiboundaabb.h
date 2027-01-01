#pragma once
#include <directxmath.h>
#include "bsmain/bsmultiboundshape.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSMultiBound;
class BSMultiBoundAABB;
class NiBound;
class NiCloningProcess;
class NiFrustumPlanes;
class NiObject;
class NiPlane;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTransform;

class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    virtual bool IntersectPlane(const NiPlane &aPlane) const;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(BSMultiBoundAABB *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    static NiObject *CreateObject();
    static void *operator new(unsigned __int64, void *);
    static void *operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void *ptr);
    BSMultiBoundAABB(const NiPoint3 &arCenter, const NiPoint3 &arHalfExtents) {
        Center.x = arCenter.x;
        Center.y = arCenter.y;
        Center.z = arCenter.z;
        HalfExtents.x = arHalfExtents.x;
        HalfExtents.y = arHalfExtents.y;
        HalfExtents.z = arHalfExtents.z;
    }
    BSMultiBoundAABB();
    virtual BSMultiBoundShape::BSMBShapeType QType() const;
    const NiPoint3A & QCenter() const { return Center; }
    const NiPoint3A & QHalfExtents() const { return HalfExtents; }
    virtual void SetCenter(const NiPoint3 &arCenter);
    void SetHalfExtents(const NiPoint3 &arHalfExtents) {
        HalfExtents.x = arHalfExtents.x;
        HalfExtents.y = arHalfExtents.y;
        HalfExtents.z = arHalfExtents.z;
    }
    void GetVertices(NiPoint3 *apPoints) const;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const BSMultiBound &aTargetBound) const;
    virtual BSMultiBoundShape::BSMBIntersectResult CheckBound(const NiBound &aTargetBound) const;
    virtual bool WithinFrustum(const NiFrustumPlanes &aPlanes) const;
    bool WithinPlanes(const DirectX::XMFLOAT4A *apPlanes) const;
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes &aPlanes) const;
    virtual void GetNiBound(NiBound &aBound) const;
#ifdef BETAVERSION
    virtual void MakeDebugGeom(NiNode *apParentNode, const NiColorA &akBaseColor) const;
    virtual int QDebugGeomLineSize() const;
    virtual int QDebugGeomShapeSize() const;
#endif
    virtual bool GetPointWithin(const NiPoint3 &kpoint) const;
    virtual bool MoveToWorld(const NiTransform &akWorld);
    virtual float QMultiBoundRadius() const;
    static const NiRTTI ms_RTTI;
protected:
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};
