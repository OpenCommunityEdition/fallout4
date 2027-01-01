#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhkshape.h"
#include "havok/physics2012/collide/shape/misc/transform/hkptransformshape.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkSerializableCinfo;
class hkTransformf;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkTransformShapeCinfo : public hkShapeCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkTransformShapeCinfo() : m_childShape(0) { m_transform.setIdentity(); }
    void Scale(float afScale);
    void WriteCInfo(NiStream &arStream) const;
    const hkpShape *m_childShape;
    bhkTransform m_transform;
};

class bhkTransformShape : public bhkShape {
public:
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static NiObject *CreateObject();
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkTransformShape(const hkTransformShapeCinfo &);
    bhkTransformShape() { ++iCount; }
    virtual ~bhkTransformShape();
    hkpTransformShape *Gethk() const { return static_cast<hkpTransformShape *>(phkObject); }
    hkpTransformShape *operator*() const { return Gethk(); }
    hkTransformShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkTransformShapeCinfo &>(CreateCinfo(bc));
    }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkTransformShapeCinfo); }
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual bool CanShare(NiCloningProcess &arCloneData) const;
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    const hkpShape *GetChildhkShape() {
        hkpTransformShape *ps = Gethk();
        return ps ? ps->getChildShape() : 0;
    }
    bhkShape *GetChildShape() const {
        hkpTransformShape *ps = Gethk();
        return bhkShape::Getbhk(ps ? ps->getChildShape() : 0);
    }
    void SetTransform(const hkTransformf &);
    void GetTransform(hkTransformf &arTrans) {
        hkpTransformShape *ps = Gethk();
        arTrans = ps ? ps->getTransform() : hkTransformf::getIdentity();
    }
    const hkTransformf &GethkTransform() {
        hkpTransformShape *ps = Gethk();
        return ps ? ps->getTransform() : hkTransformf::getIdentity();
    }
    static bhkTransformShape *Getbhk(const hkpShape *);
protected:
    void AddbhkShapeRef();
    void RembhkShapeRef();
    virtual void Link(bool abAttach);
    void CopyCinfo(hkTransformShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
