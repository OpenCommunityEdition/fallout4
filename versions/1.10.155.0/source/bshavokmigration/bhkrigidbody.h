#pragma once
#include "bscore/bstarray.h"
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkentity.h"
#include "havok/physics2012/collide/agent/collidable/hkpcollidablequalitytype.h"
#include "havok/physics2012/dynamics/common/hkpmaterial.h"
#include "havok/physics2012/dynamics/entity/hkprigidbody.h"
#include "havok/physics2012/dynamics/entity/hkprigidbodycinfo.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"

class BSTArrayHeapAllocator;
class CMigrationFilter;
class NiAVObject;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiPoint3;
class NiQuaternion;
class NiRTTI;
class NiStream;
class bhkMigrationWorld;
class bhkRefObject;
class bhkSerializable;
class bhkShape;
class hkAabb;
class hkBool;
class hkLocalFrame;
class hkMatrix3f;
class hkQuaternionf;
class hkSerializableCinfo;
class hkTransformf;
class hkVector4f;
class hkpShape;
struct bhkRigidBody20101Cinfo;
struct bhkRigidBody20102Cinfo;
struct bhkRigidBody551Cinfo;
struct bhkRigidBody610Cinfo;
struct bhkRigidBody650Cinfo;
struct bhkRigidBody660Cinfo;
template <class T> class NiPointer;
template <class T> class NiTPrimitiveArray;

struct bhkRigidBodyCinfo : public hkEntityCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    bhkRigidBodyCinfo();
    void ToHK();
    void FromHK();
    bhkRigidBodyCinfo &operator=(const bhkRigidBody20102Cinfo &arInfo);
    bhkRigidBodyCinfo &operator=(const bhkRigidBody20101Cinfo &arInfo);
    bhkRigidBodyCinfo &operator=(const bhkRigidBody660Cinfo &arInfo);
    bhkRigidBodyCinfo &operator=(const bhkRigidBody650Cinfo &arInfo);
    bhkRigidBodyCinfo &operator=(const bhkRigidBody610Cinfo &arInfo);
    bhkRigidBodyCinfo &operator=(const bhkRigidBody551Cinfo &arInfo);
    hkpRigidBodyCinfo &GetHK() { return hk; }
    void Scale(float afScale);
    void SetCollisionFilter(unsigned int aiFilter) {
        m_collisionFilterInfo = aiFilter;
        hk.m_collisionFilterInfo = aiFilter;
    }
    void SetShape(const bhkShape *);
    void SetShape(const hkpShape *);
    void SetCollisionResponse(hkpMaterial::ResponseType aeType);
    void SetContactCallbackDelay(unsigned short);
    void SetPosition(const hkVector4f &arPos) { hk.m_position = arPos; }
    void SetRotation(const hkQuaternionf &arRot) { hk.m_rotation = arRot; }
    void SetLinearVelocity(const hkVector4f &arVel) { hk.m_linearVelocity = arVel; }
    void SetAngularVelocity(const hkVector4f &arVel) { hk.m_angularVelocity = arVel; }
    void SetInertiaTensor(const hkMatrix3f &arTensor);
    void SetCenterOfMass(const hkVector4f &arMass) { hk.m_centerOfMass = arMass; }
    void SetMass(float afMass) { hk.m_mass = afMass; }
    void SetLinearDamping(float afDamping) { hk.m_linearDamping = afDamping; }
    void SetAngularDamping(float afDamping) { hk.m_angularDamping = afDamping; }
    void SetTimeFactor(float afTimeFactor) { hk.m_timeFactor = afTimeFactor; }
    float SetRollingFrictionMult() const;
    void SetRollingFrictionMult(float afRollingFrictionMult) { hk.m_rollingFrictionMultiplier = afRollingFrictionMult; }
    void SetFriction(float afFriction) { hk.m_friction = afFriction; }
    void SetRestitution(float afRest) { hk.m_restitution = afRest; }
    void SetMaxLinearVelocity(float afVel) { hk.m_maxLinearVelocity = afVel; }
    void SetMaxAngularVelocity(float afVel) { hk.m_maxAngularVelocity = afVel; }
    void SetAllowedPenetrationDepth(float afDepth) { hk.m_allowedPenetrationDepth = afDepth; }
    void SetMotionType(hkpMotion::MotionType aeType);
    void SetEnableDeactivation(hkBool abType) { hk.m_enableDeactivation = abType; }
    void SetSolverDeactivation(hkpRigidBodyCinfo::SolverDeactivation aeType);
    void SetQualityType(hkpCollidableQualityType aeType);
    void SetLocalFrame(hkLocalFrame *apLocalFrame) { hk.m_localFrame = apLocalFrame; }
    void SetGravityFactor(float afGravityFactor) { hk.m_gravityFactor = afGravityFactor; }
    void SetAutoRemoveLevel(signed char aiLevel) { hk.m_autoRemoveLevel = aiLevel; }
    void SetContactPointDelay(unsigned short auiDelay) { hk.m_contactPointCallbackDelay = auiDelay; }
    CMigrationFilter GetCollisionFilter() const;
    const hkpShape *GetShape() const;
    hkpMaterial::ResponseType GetCollisionResponse() const;
    unsigned short GetContactCallbackDelay() const;
    hkVector4f &GetPosition() { return hk.m_position; }
    const hkVector4f &GetPosition() const { return hk.m_position; }
    hkQuaternionf &GetRotation() { return hk.m_rotation; }
    const hkQuaternionf &GetRotation() const { return hk.m_rotation; }
    const hkVector4f &GetLinearVelocity() const { return hk.m_linearVelocity; }
    const hkVector4f &GetAngularVelocity() const { return hk.m_angularVelocity; }
    hkMatrix3f &GetInertiaTensor() { return hk.m_inertiaTensor; }
    const hkVector4f &GetCenterOfMass() const { return hk.m_centerOfMass; }
    float GetMass() const { return hk.m_mass; }
    float GetLinearDamping() const { return hk.m_linearDamping; }
    float GetAngularDamping() const { return hk.m_angularDamping; }
    float GetTimeFactor() const;
    float GetFriction() const { return hk.m_friction; }
    float GetRestitution() const { return hk.m_restitution; }
    float GetMaxLinearVelocity() const { return hk.m_maxLinearVelocity; }
    float GetMaxAngularVelocity() const { return hk.m_maxAngularVelocity; }
    float GetAllowedPenetrationDepth() const { return hk.m_allowedPenetrationDepth; }
    hkpMotion::MotionType GetMotionType() const;
    hkBool QEnableDeactivation() const;
    hkpRigidBodyCinfo::SolverDeactivation GetSolverDeactivation() const;
    hkpCollidableQualityType GetQualityType() const;
    hkLocalFrame *GetLocalFrame() const;
    float GetGravityFactor() const;
    signed char GetAutoRemoveLevel() const;
    unsigned short GetContactPointDelay() const;
    const char *GetQualityTypeString();
    void WriteCInfo(NiStream &arStream) const;
    void Load(NiStream &arStream);
protected:
    void SetMotionTypeFromPre660(const hkpMotion::MotionType &areMotionType);
    hkpRigidBodyCinfo hk;
};

class bhkRigidBody : public bhkEntity {
public:
    virtual hkVector4f &GetPosition(hkVector4f &arPos);
    virtual hkQuaternionf &GetRotation(hkQuaternionf &arRot);
    virtual void SetPosition(const hkVector4f &arPos);
    virtual void SetRotation(const hkQuaternionf &arRot);
    virtual void SetPosRot(const hkVector4f &arPos, const hkQuaternionf &arRot);
    virtual hkVector4f &GetCenterOfMassLocal(hkVector4f &arCOM);
    virtual hkVector4f &GetCenterOfMassInWorld(hkVector4f &arCOM);
    virtual hkTransformf &GetTransform(hkTransformf &arTrans);
    virtual void GetAabb(hkAabb &arOut);
protected:
    virtual void SetHavokAssertState(bool abEnabled);
public:
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
private:
    bhkRigidBody(const bhkRigidBody &);
public:
    bhkRigidBody(const bhkRigidBodyCinfo &);
    bhkRigidBody() {}
    virtual ~bhkRigidBody();
    virtual bhkRigidBody *IsBhkRigidBody() const;
    hkpRigidBody *Gethk() const { return static_cast<hkpRigidBody *>(phkObject); }
    hkpRigidBody *operator*() const { return Gethk(); }
    bhkRigidBodyCinfo &GetCinfo() {
        bool bc;
        return static_cast<bhkRigidBodyCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual int LoadCInfo(NiStream &arStream);
    virtual void KillCinfo(bool abCreated);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual unsigned int QCinfoSize() const { return sizeof(bhkRigidBodyCinfo); }
    void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual bool Add(bhkMigrationWorld *apWorld);
    virtual bool ForceAdd(bhkMigrationWorld *apWorld);
    virtual bool Remove();
    virtual NiAVObject *CreateDisplayGeometry(NiNode *apNode);
    float GetMass();
    float GetDynamicMass();
    void SetMass(float afMass) {
        if (phkObject)
            static_cast<hkpRigidBody *>(phkObject)->setMass(afMass);
    }
    void SetDynamicMass(float afMass);
    void GetPosition(NiPoint3 &arPos);
    void GetRotation(NiQuaternion &arRot);
    void SetPosition(const NiPoint3 &arPos);
    void SetRotation(const NiQuaternion &arRot);
    bool SetMotionType(hkpMotion::MotionType aeMotion);
    hkpMotion::MotionType GetMotionType();
    void GetAabbLocal(hkAabb &arOut);
    const hkVector4f &GetLinearVelocity();
    void GetLinearVelocity(NiPoint3 &arPos);
    float GetMaxLinearVelocity();
    float GethkMaxLinearVelocity();
    hkpMotion *GetStoredDynamicMotion() {
        if (phkObject)
            return static_cast<hkpRigidBody *>(phkObject)->getStoredDynamicMotion();
        return 0;
    }
    const hkVector4f &GetAngularVelocity();
    void GetAngularVelocity(NiPoint3 &);
    const float GetMaxAngularVelocity();
    void SetActive(bool abTF);
    bool IsActive();
    void SetLinearVelocity(const hkVector4f &arVel);
    void SetLinearVelocity(const NiPoint3 &arVel);
    void SetAngularVelocity(const hkVector4f &arVel);
    void SetAngularVelocity(const NiPoint3 &arVel);
    bool QOkToMove();
    void SetMaxLinearVelocity(float &);
    void SethkMaxLinearVelocity(float);
    void SetMaxAngularVelocity(float);
    hkMatrix3f &GetInertiaLocal(hkMatrix3f &);
    void ApplyLinearImpulse(const hkVector4f &arImpulse);
    void ApplyLinearImpulse(const NiPoint3 &arImpulse);
    void ApplyAngularImpulse(const hkVector4f &arImpulse);
    void ApplyAngularImpulse(const NiPoint3 &arImpulse);
    void ApplyPointImpulse(const hkVector4f &arImpulse, const hkVector4f &arLocation);
    void ApplyPointImpulse(const NiPoint3 &arImpulse, const NiPoint3 &arLocation);
    static bhkRigidBody *Getbhk(const hkpRigidBody *apBody);
    static void SetMassProperties(bhkRigidBodyCinfo &arInfo);
    void RemoveActCon(bhkRefObject *apActCon);
    void AddActCon(bhkRefObject *apActCon);
    unsigned int GetActConCount() const { return ActionConstraint.QSize(); }
    const BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator> &GetActConArray() const { return ActionConstraint; }
    void AddActConToWorld(bhkMigrationWorld *apWorld);
    bool QDynamic() const;
    void SetDynamic(bool);
    bool QDisabled() const { return ((iFlags >> 6) & 1) != 0; }
    void SetDisabled(bool abTF) {
        if (abTF)
            iFlags |= DISABLED;
        else
            iFlags &= ~DISABLED;
    }
    bool SetRagdollMotion(hkpMotion::MotionType);
    void ApplyKeyframe(const hkVector4f &arNewPos, const hkQuaternionf &arNewRot, float afInvDeltaTime, float afVelGain);
    void ApplyHardKeyframe(const NiPoint3 &arPos, const NiQuaternion &arRot);
    void Fix(bool abConstrainAngularDOF);
    void UnFix(bool abAddRemainingConstraints);
    void RemoveActionConstraintsFromWorld();
    void RemoveActionConstraints();
    static void RemoveAllActionConstraints(NiAVObject *);
    static void SetStartInactive(bool);
    static bool QStartInactive() { return bStartInactive; }
    static bool IsMotionTypeFixedOrKeyframed(hkpMotion::MotionType aeMotion) {
        return aeMotion >= hkpMotion::MOTION_KEYFRAMED && aeMotion <= hkpMotion::MOTION_FIXED;
    }
    static bool IsMotionTypeDynamic(const hkpMotion::MotionType &areMotion);
    static bhkRigidBody *FindHeaviestRigidBody(NiAVObject *ap3D);
protected:
    virtual void Kill();
    static void AddMotionType(NiTPrimitiveArray<const char *> *apStrings, hkpMotion::MotionType aeType);
    void CopyCinfo(bhkRigidBodyCinfo &arInfo);
private:
    bhkRigidBody &operator=(const bhkRigidBody &);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
protected:
    static bool bStartInactive;
    BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator> ActionConstraint;
};
