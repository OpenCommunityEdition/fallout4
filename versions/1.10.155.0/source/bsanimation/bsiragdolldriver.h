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
    bool HasRagdoll() const;
    bool GetWroteTransformToCharacter() const;
    bool AddRagdollToPhysicsWorld();
    bool RemoveRagdollFromPhysicsWorld();
    void SetPhysicsWorld(bhkWorld * pPhysicsWorld);
    void ResetRagdoll();
    void InitRagdoll();
    bool IsPhysicsDriven() const;
    void UpdateRagdollConstraints();
    void ChangeMotionOnAttachments(hknpMotionPropertiesId::Preset aeType);
    void RemoveAttachmentsFromWorld();
    void RestoreOriginalMassInRagdoll();
    void SetRagdollTargetSync(bool abSync);
    void EaseInConstraints(float afDuration);
    void SetConstraintsEnabledForUnlockedBones(bool abEnabled);
    void UpdateRagdollConstraintState();
    void GetRagdollPoseAABB(hkAabb & arPoseAABBOut) const;
    void GetRagdollPhysicsWorld(hknpBSWorld *& arpWorld, bhkWorld *& arpbhkWorld);
    void RagdollInstanceCreated(hknpBSWorld * apWorld);
    void ReleaseRagdoll();
    void SetRagdollInWorldCacheValue(bool aInWorld);
private:
    BSIRagdollDriver(const BSIRagdollDriver &);
protected:
    BSIRagdollDriver();
private:
    BSIRagdollDriver & operator=(const BSIRagdollDriver &);
};
