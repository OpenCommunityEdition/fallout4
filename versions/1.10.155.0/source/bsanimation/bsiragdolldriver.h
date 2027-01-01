#pragma once
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

class BSIRagdollDriver;
class bhkWorld;
class hkAabb;
class hknpBSWorld;

class BSIRagdollDriver {
public:
    virtual ~BSIRagdollDriver();
private:
    virtual bool HasRagdollImpl() const = 0;
    virtual bool GetWroteTransformToCharacterImpl() const = 0;
    virtual bool AddRagdollToPhysicsWorldImpl() = 0;
    virtual bool RemoveRagdollFromPhysicsWorldImpl() = 0;
    virtual void SetPhysicsWorldImpl(bhkWorld *) = 0;
    virtual void ResetRagdollImpl() = 0;
    virtual void InitRagdollImpl() = 0;
    virtual void UpdateRagdollConstraintsImpl() = 0;
    virtual void ChangeMotionOnAttachmentsImpl(hknpMotionPropertiesId::Preset) = 0;
    virtual void RemoveAttachmentsFromWorldImpl() = 0;
    virtual void RestoreOriginalMassInRagdollImpl() = 0;
    virtual void SetRagdollTargetSyncImpl(bool) = 0;
    virtual void EaseInConstraintsImpl(float) = 0;
    virtual void SetConstraintsEnabledForUnlockedBonesImpl(bool) = 0;
    virtual void UpdateRagdollConstraintStateImpl() = 0;
    virtual void GetRagdollPoseAABBImpl(hkAabb &) const = 0;
    virtual void GetRagdollPhysicsWorldImpl(hknpBSWorld *&, bhkWorld *&) = 0;
    virtual void RagdollInstanceCreatedImpl(hknpBSWorld *) = 0;
    virtual bool IsPhysicsDrivenImpl() const = 0;
    virtual void ReleaseRagdollImpl() = 0;
    virtual void SetRagdollInWorldCacheValueImpl(bool) = 0;
public:
    bool HasRagdoll() const { return HasRagdollImpl(); }
    bool GetWroteTransformToCharacter() const { return GetWroteTransformToCharacterImpl(); }
    bool AddRagdollToPhysicsWorld() { return AddRagdollToPhysicsWorldImpl(); }
    bool RemoveRagdollFromPhysicsWorld() { return RemoveRagdollFromPhysicsWorldImpl(); }
    void SetPhysicsWorld(bhkWorld * pPhysicsWorld) { SetPhysicsWorldImpl(pPhysicsWorld); }
    void ResetRagdoll() { ResetRagdollImpl(); }
    void InitRagdoll() { InitRagdollImpl(); }
    bool IsPhysicsDriven() const { return IsPhysicsDrivenImpl(); }
    void UpdateRagdollConstraints() { UpdateRagdollConstraintsImpl(); }
    void ChangeMotionOnAttachments(hknpMotionPropertiesId::Preset aeType) { ChangeMotionOnAttachmentsImpl(aeType); }
    void RemoveAttachmentsFromWorld() { RemoveAttachmentsFromWorldImpl(); }
    void RestoreOriginalMassInRagdoll() { RestoreOriginalMassInRagdollImpl(); }
    void SetRagdollTargetSync(bool abSync) { SetRagdollTargetSyncImpl(abSync); }
    void EaseInConstraints(float afDuration) { EaseInConstraintsImpl(afDuration); }
    void SetConstraintsEnabledForUnlockedBones(bool abEnabled) { SetConstraintsEnabledForUnlockedBonesImpl(abEnabled); }
    void UpdateRagdollConstraintState() { UpdateRagdollConstraintStateImpl(); }
    void GetRagdollPoseAABB(hkAabb & arPoseAABBOut) const { GetRagdollPoseAABBImpl(arPoseAABBOut); }
    void GetRagdollPhysicsWorld(hknpBSWorld *& arpWorld, bhkWorld *& arpbhkWorld) { GetRagdollPhysicsWorldImpl(arpWorld, arpbhkWorld); }
    void RagdollInstanceCreated(hknpBSWorld * apWorld) { RagdollInstanceCreatedImpl(apWorld); }
    void ReleaseRagdoll() { ReleaseRagdollImpl(); }
    void SetRagdollInWorldCacheValue(bool aInWorld) { SetRagdollInWorldCacheValueImpl(aInWorld); }
private:
    BSIRagdollDriver(const BSIRagdollDriver &);
protected:
    BSIRagdollDriver() {}
private:
    BSIRagdollDriver & operator=(const BSIRagdollDriver &);
};
