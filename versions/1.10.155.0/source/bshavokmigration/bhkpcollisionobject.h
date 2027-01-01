#pragma once
#include "bshavokmigration/bhknicollisionobject.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"

class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkAabbPhantom;
class bhkWorldObject;
class hkpPhantom;
template <class T> class NiTPrimitiveArray;

class bhkPCollisionObject : public bhkNiCollisionObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(bhkPCollisionObject *apDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static NiObject *CreateObject();
    bhkPCollisionObject(NiAVObject *);
    bhkPCollisionObject() {}
    bhkAabbPhantom *GetPhantom();
    virtual void hktoNiTransform();
    virtual void NitohkTransform();
    virtual bool QKeyframe();
    virtual void ClearVelocities();
    virtual void SetMotionType(hkpMotion::MotionType, bhkWorldObject *, bool);
    virtual void AddViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    static bhkPCollisionObject *Getbhk(const hkpPhantom *);
    static bhkPCollisionObject *GetbhkPCollisionObject(NiAVObject *);
    static const NiRTTI ms_RTTI;
};
