#pragma once
#include "bshavokmigration/bhkconvexshape.h"
#include "havok/physics2012/collide/shape/convex/sphere/hkpsphereshape.h"

class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiRTTI;
class bhkSerializable;
class hkSerializableCinfo;
class hkpShape;
template <class T> class NiTPrimitiveArray;

struct hkSphereShapeCinfo : public hkConvexShapeCinfo {
    hkSphereShapeCinfo() {}
};

class bhkSphereShape : public bhkConvexShape {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkSphereShape(float, bool);
    bhkSphereShape(const hkSphereShapeCinfo &arInfo);
    bhkSphereShape() { ++iCount; }
    virtual ~bhkSphereShape();
    hkpSphereShape *Gethk() const { return static_cast<hkpSphereShape *>(phkObject); }
    hkpSphereShape *operator*() const { return Gethk(); }
    hkSphereShapeCinfo &GetCinfo() {
        bool bResult;
        return static_cast<hkSphereShapeCinfo &>(CreateCinfo(bResult));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    void Init(float arInfo);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return 8; }
    virtual void BuildDisplayGeometry(NiNode *, const NiColor &);
    static bhkSphereShape *Getbhk(const hkpShape *);
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
