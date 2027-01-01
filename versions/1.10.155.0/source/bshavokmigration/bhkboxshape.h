#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkconvexshape.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/physics2012/collide/shape/convex/box/hkpboxshape.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkSerializableCinfo;
class hkVector4f;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkBoxShapeCinfo : public hkConvexShapeCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkBoxShapeCinfo() { m_halfExtents.setAll3(1.0f); }
    void Scale(float afScale);
    __declspec(align(16)) bhkVector4 m_halfExtents;
};

class bhkBoxShape : public bhkConvexShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkBoxShape(const hkVector4f &);
    bhkBoxShape(const NiPoint3 &);
    bhkBoxShape(const hkBoxShapeCinfo &);
    bhkBoxShape() { ++iCount; }
    virtual ~bhkBoxShape();
    hkpBoxShape *Gethk() const { return static_cast<hkpBoxShape *>(phkObject); }
    hkpBoxShape *operator*() const { return Gethk(); }
    hkBoxShapeCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkBoxShapeCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    void Init(const hkVector4f &arInfo);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkBoxShapeCinfo); }
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    void SetHalfExtents(const hkVector4f &);
    void SetHalfExtents(const NiPoint3 &);
    NiPoint3 GetHalfExtents() {
        NiPoint3 halfExtents;
        return HK2NIMIGRATION(halfExtents, GethkHalfExtents());
    }
    const hkVector4f &GethkHalfExtents() {
        hkpBoxShape *pb = Gethk();
        return pb ? pb->getHalfExtents() : hkVector4f::getZero();
    }
    static bhkBoxShape *Getbhk(const hkpShape *);
protected:
    void CopyCinfo(hkBoxShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
