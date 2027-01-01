#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhkshape.h"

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
class hkpTransformShape;
template <class T> class NiTPrimitiveArray;

struct hkTransformShapeCinfo : public hkShapeCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkTransformShapeCinfo();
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
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkTransformShape(const hkTransformShapeCinfo &);
    bhkTransformShape();
    virtual ~bhkTransformShape();
    hkpTransformShape *Gethk() const;
    hkpTransformShape *operator*() const;
    hkTransformShapeCinfo &GetCinfo();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const;
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual bool CanShare(NiCloningProcess &arCloneData) const;
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    const hkpShape *GetChildhkShape();
    bhkShape *GetChildShape() const;
    void SetTransform(const hkTransformf &);
    void GetTransform(hkTransformf &arTrans);
    const hkTransformf &GethkTransform();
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
