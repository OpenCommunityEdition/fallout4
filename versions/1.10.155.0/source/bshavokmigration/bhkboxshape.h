#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhkmigrationconvert.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkSerializableCinfo;
class hkVector4f;
class hkpBoxShape;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkBoxShapeCinfo : public hkConvexShapeCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkBoxShapeCinfo();
    void Scale(float afScale);
    __declspec(align(16)) bhkVector4 m_halfExtents;
};

class bhkBoxShape : public bhkConvexShape {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkBoxShape(const hkVector4f &);
    bhkBoxShape(const NiPoint3 &);
    bhkBoxShape(const hkBoxShapeCinfo &);
    bhkBoxShape();
    virtual ~bhkBoxShape();
    hkpBoxShape *Gethk() const;
    hkpBoxShape *operator*() const;
    hkBoxShapeCinfo &GetCinfo();
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    void Init(const hkVector4f &arInfo);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const;
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    void SetHalfExtents(const hkVector4f &);
    void SetHalfExtents(const NiPoint3 &);
    NiPoint3 GetHalfExtents();
    const hkVector4f &GethkHalfExtents();
    static bhkBoxShape *Getbhk(const hkpShape *);
protected:
    void CopyCinfo(hkBoxShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
