#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkrigidbody.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/dynamics/entity/hkprigidbody.h"

class NiAVObject;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiPoint3;
class NiQuaternion;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkSerializableCinfo;
class hkTransformf;
class hkpRigidBodyCinfo;
class hkpWorldObject;
struct bhkRigidBodyCinfo;
template <class T> class NiTPrimitiveArray;

class bhkRigidBodyT : public bhkRigidBody {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    bhkRigidBodyT(bhkRigidBody *apBody);
    bhkRigidBodyT(const bhkRigidBodyCinfo &apBody);
    bhkRigidBodyT() { ++iCount; }
    virtual ~bhkRigidBodyT();
    hkpRigidBody *Gethk() const { return static_cast<hkpRigidBody *>(phkObject); }
    hkpRigidBody *operator*() const { return Gethk(); }
    bhkRigidBodyCinfo &GetCinfo() {
        bool bc;
        return static_cast<bhkRigidBodyCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(bhkSerializable *pDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual hkVector4f &GetPosition(hkVector4f &arPos);
    virtual hkQuaternionf &GetRotation(hkQuaternionf &arRot);
    virtual void SetPosition(const hkVector4f &arPos);
    virtual void SetRotation(const hkQuaternionf &arRot);
    virtual void SetPosRot(const hkVector4f &arPos, const hkQuaternionf &arRot);
    virtual hkVector4f &GetCenterOfMassInWorld(hkVector4f &arCOM);
    virtual hkTransformf &GetTransform(hkTransformf &arTrans);
    virtual NiAVObject *CreateDisplayGeometry(NiNode *apNode);
    const hkVector4f &GetLocalPos() { return LocalPos; }
    void GetLocalPos(NiPoint3 &arPos);
    void SetLocalPos(const hkVector4f &);
    void SetLocalPos(const NiPoint3 &);
    const hkQuaternionf &GetLocalRot() { return LocalRot; }
    void GetLocalRot(NiQuaternion &arRot);
    void SetLocalRot(const hkQuaternionf &);
    void SetLocalRot(const NiQuaternion &);
    static bhkRigidBodyT *Getbhk(const hkpWorldObject *);
    static void SetMassProperties(hkpRigidBodyCinfo &);
protected:
    virtual void PostInit(const hkSerializableCinfo &arInfo);
    void CopyCinfo(bhkRigidBodyCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
protected:
    hkQuaternionf LocalRot;
    hkVector4f LocalPos;
};
