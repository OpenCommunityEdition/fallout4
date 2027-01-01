#pragma once
#include "bshavokmigration/bhknicollisionobject.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"

class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiUpdateData;
class bhkRigidBody;
class bhkWorldObject;
class hkpRigidBody;
template <class T> class NiTPrimitiveArray;

class bhkCollisionObject : public bhkNiCollisionObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(bhkCollisionObject *apDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static NiObject *CreateObject();
    bhkCollisionObject(NiAVObject *apObject) : bhkNiCollisionObject(apObject) {}
    bhkCollisionObject() {}
    bhkRigidBody *GetRigidBody();
    virtual void hktoNiTransform();
    virtual void NitohkTransform();
    virtual void UpdateWorldData(NiUpdateData &UpdateData);
    virtual bool QKeyframe();
    virtual void ClearVelocities();
    virtual void SetMotionType(hkpMotion::MotionType aeType, bhkWorldObject *apObject, bool abAllowActivate);
    virtual void AddViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    virtual NiPoint3 GetVelocity();
    static bhkCollisionObject *Getbhk(const hkpRigidBody *apBody);
    bool QUseVel();
    void SetUseVel(bool abTF) { m_uFlags.SetBit(abTF, 32); }
    static bhkCollisionObject *GetbhkCollisionObject(NiAVObject *apObject);
    static const NiRTTI ms_RTTI;
};
