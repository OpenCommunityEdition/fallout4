#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/physics2012/collide/shape/convex/convextransform/hkpconvextransformshape.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class bhkShape;
class hkSerializableCinfo;
class hkTransformf;
class hkpConvexShape;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkConvexTransformShapeCinfo : public hkConvexShapeCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkConvexTransformShapeCinfo() : m_childShape(0) { m_transform.setIdentity(); }
    void Scale(float afScale);
    void WriteCInfo(NiStream &arStream) const;
    const hkpConvexShape *m_childShape;
    hkTransformf m_transform;
};

class bhkConvexTransformShape : public bhkConvexShape {
public:
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static NiObject *CreateObject();
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkConvexTransformShape(const hkConvexTransformShapeCinfo &);
    bhkConvexTransformShape() { ++iCount; }
    virtual ~bhkConvexTransformShape();
    hkpConvexTransformShape *Gethk() const { return static_cast<hkpConvexTransformShape *>(phkObject); }
    hkpConvexTransformShape *operator*() const { return Gethk(); }
    hkConvexTransformShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkConvexTransformShapeCinfo &>(CreateCinfo(bc));
    }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkConvexTransformShapeCinfo); }
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual bool CanShare(NiCloningProcess &arCloneData) const;
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    const hkpConvexShape *GetChildhkShape() {
        hkpConvexTransformShape *ps = Gethk();
        return ps ? ps->getChildShape() : 0;
    }
    bhkShape *GetChildShape() const {
        hkpConvexTransformShape *ps = Gethk();
        return bhkShape::Getbhk(ps ? ps->getChildShape() : 0);
    }
    void GetTransform(hkTransformf &arTrans) {
        hkpConvexTransformShape *ps = Gethk();
        if (ps)
            ps->getTransform(&arTrans);
        else
            arTrans = hkTransformf::getIdentity();
    }
    static bhkConvexTransformShape *Getbhk(const hkpShape *);
protected:
    void AddbhkShapeRef();
    void RembhkShapeRef();
    void CopyCinfo(hkConvexTransformShapeCinfo &arInfo);
    virtual void Link(bool abAttach);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
