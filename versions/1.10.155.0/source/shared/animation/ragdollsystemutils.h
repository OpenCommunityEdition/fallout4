#pragma once
#include "bscore/bscoretypes.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

class BShkbAnimationGraph;
class bhkWorld;
class hkAabb;
class hknpBSWorld;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace RagdollSystemUtils { struct AddRagdollToWorldFunctor; struct ChangeMotionOnAttachments; struct EaseInRagdollConstraints; struct GetRagdollPhysicsWorldFunctor; struct GetRagdollPoseAABBFunctor; struct HasRagdollFunctor; struct InitRagdollFunctor; struct RagdollInstanceCreated; struct RemoveAttachmentsFromWorldFunctor; struct RemoveRagdollFromWorldFunctor; struct ResetRagdollFunctor; struct RestoreOriginalMassInRagdollFunctor; struct SetPhysicsWorldFunctor; struct SetRagdollGraphSyncFunctor; struct SetRagdollInWorldCacheValue; struct SetUnlockedBoneConstraintsEnabledFunctor; struct UpdateRagdollConstraintStateFunctor; struct UpdateRagdollConstraints; }

namespace RagdollSystemUtils {

struct HasRagdollFunctor {
private:
    HasRagdollFunctor(const RagdollSystemUtils::HasRagdollFunctor &);
public:
    HasRagdollFunctor() : bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::HasRagdollFunctor & operator=(const RagdollSystemUtils::HasRagdollFunctor &);
public:
    bool bSuccess;  // 0x0
};

struct RemoveRagdollFromWorldFunctor {
private:
    RemoveRagdollFromWorldFunctor(const RagdollSystemUtils::RemoveRagdollFromWorldFunctor &);
public:
    RemoveRagdollFromWorldFunctor() : bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::RemoveRagdollFromWorldFunctor & operator=(const RagdollSystemUtils::RemoveRagdollFromWorldFunctor &);
public:
    bool bSuccess;  // 0x0
};

struct AddRagdollToWorldFunctor {
private:
    AddRagdollToWorldFunctor(const RagdollSystemUtils::AddRagdollToWorldFunctor &);
public:
    AddRagdollToWorldFunctor() : bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::AddRagdollToWorldFunctor & operator=(const RagdollSystemUtils::AddRagdollToWorldFunctor &);
public:
    bool bSuccess;  // 0x0
};

struct SetPhysicsWorldFunctor {
private:
    SetPhysicsWorldFunctor(const RagdollSystemUtils::SetPhysicsWorldFunctor & apWorld);
public:
    SetPhysicsWorldFunctor(bhkWorld * apWorld) : pWorld(apWorld), bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::SetPhysicsWorldFunctor & operator=(const RagdollSystemUtils::SetPhysicsWorldFunctor &);
public:
    bhkWorld * const pWorld;  // 0x0
    bool bSuccess;  // 0x8
};

struct ResetRagdollFunctor {
private:
    ResetRagdollFunctor(const RagdollSystemUtils::ResetRagdollFunctor &);
public:
    ResetRagdollFunctor() : bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::ResetRagdollFunctor & operator=(const RagdollSystemUtils::ResetRagdollFunctor &);
public:
    bool bSuccess;  // 0x0
};

struct InitRagdollFunctor {
private:
    InitRagdollFunctor(const RagdollSystemUtils::InitRagdollFunctor &);
public:
    InitRagdollFunctor() : bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::InitRagdollFunctor & operator=(const RagdollSystemUtils::InitRagdollFunctor &);
public:
    bool bSuccess;  // 0x0
};

struct UpdateRagdollConstraints {
private:
    UpdateRagdollConstraints(const RagdollSystemUtils::UpdateRagdollConstraints &);
public:
    UpdateRagdollConstraints() : bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::UpdateRagdollConstraints & operator=(const RagdollSystemUtils::UpdateRagdollConstraints &);
public:
    bool bSuccess;  // 0x0
};

struct SetRagdollGraphSyncFunctor {
private:
    SetRagdollGraphSyncFunctor(const RagdollSystemUtils::SetRagdollGraphSyncFunctor & abGraphSync);
public:
    SetRagdollGraphSyncFunctor(bool abGraphSync) : bSuccess(false), bGraphSync(abGraphSync) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::SetRagdollGraphSyncFunctor & operator=(const RagdollSystemUtils::SetRagdollGraphSyncFunctor &);
public:
    bool bSuccess;  // 0x0
    const bool bGraphSync;  // 0x1
};

struct ChangeMotionOnAttachments {
private:
    ChangeMotionOnAttachments(const RagdollSystemUtils::ChangeMotionOnAttachments & aeType);
public:
    ChangeMotionOnAttachments(hknpMotionPropertiesId::Preset aeType) : eType(aeType), bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::ChangeMotionOnAttachments & operator=(const RagdollSystemUtils::ChangeMotionOnAttachments &);
public:
    const hknpMotionPropertiesId::Preset eType;  // 0x0
    bool bSuccess;  // 0x4
};

struct RemoveAttachmentsFromWorldFunctor {
private:
    RemoveAttachmentsFromWorldFunctor(const RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor &);
public:
    RemoveAttachmentsFromWorldFunctor() : bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor & operator=(const RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor &);
public:
    bool bSuccess;  // 0x0
};

struct RestoreOriginalMassInRagdollFunctor {
private:
    RestoreOriginalMassInRagdollFunctor(const RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor &);
public:
    RestoreOriginalMassInRagdollFunctor() : bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor & operator=(const RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor &);
public:
    bool bSuccess;  // 0x0
};

struct EaseInRagdollConstraints {
private:
    EaseInRagdollConstraints(const RagdollSystemUtils::EaseInRagdollConstraints & afDuration);
public:
    EaseInRagdollConstraints(float afDuration) : fDuration(afDuration), bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::EaseInRagdollConstraints & operator=(const RagdollSystemUtils::EaseInRagdollConstraints &);
public:
    const float fDuration;  // 0x0
    bool bSuccess;  // 0x4
};

struct SetUnlockedBoneConstraintsEnabledFunctor {
private:
    SetUnlockedBoneConstraintsEnabledFunctor(const RagdollSystemUtils::SetUnlockedBoneConstraintsEnabledFunctor & abEnabled);
public:
    SetUnlockedBoneConstraintsEnabledFunctor(bool abEnabled) : bSuccess(false), bEnabled(abEnabled) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::SetUnlockedBoneConstraintsEnabledFunctor & operator=(const RagdollSystemUtils::SetUnlockedBoneConstraintsEnabledFunctor &);
public:
    bool bSuccess;  // 0x0
    const bool bEnabled;  // 0x1
};

struct UpdateRagdollConstraintStateFunctor {
private:
    UpdateRagdollConstraintStateFunctor(const RagdollSystemUtils::UpdateRagdollConstraintStateFunctor &);
public:
    UpdateRagdollConstraintStateFunctor() : bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::UpdateRagdollConstraintStateFunctor & operator=(const RagdollSystemUtils::UpdateRagdollConstraintStateFunctor &);
public:
    bool bSuccess;  // 0x0
};

struct GetRagdollPoseAABBFunctor {
private:
    GetRagdollPoseAABBFunctor(const RagdollSystemUtils::GetRagdollPoseAABBFunctor & arRagdollPoseAABB);
public:
    GetRagdollPoseAABBFunctor(hkAabb & arRagdollPoseAABB) : rRagdollPoseAABB(arRagdollPoseAABB), bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::GetRagdollPoseAABBFunctor & operator=(const RagdollSystemUtils::GetRagdollPoseAABBFunctor &);
public:
    hkAabb & rRagdollPoseAABB;  // 0x0
    bool bSuccess;  // 0x8
};

struct GetRagdollPhysicsWorldFunctor {
private:
    GetRagdollPhysicsWorldFunctor(const RagdollSystemUtils::GetRagdollPhysicsWorldFunctor &);
public:
    GetRagdollPhysicsWorldFunctor() : pWorld(0), pbhkWorld(0), bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::GetRagdollPhysicsWorldFunctor & operator=(const RagdollSystemUtils::GetRagdollPhysicsWorldFunctor &);
public:
    hknpBSWorld * pWorld;  // 0x0
    bhkWorld * pbhkWorld;  // 0x8
    bool bSuccess;  // 0x10
};

struct RagdollInstanceCreated {
private:
    RagdollInstanceCreated(const RagdollSystemUtils::RagdollInstanceCreated &);
public:
    RagdollInstanceCreated() : pWorld(0), bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::RagdollInstanceCreated & operator=(const RagdollSystemUtils::RagdollInstanceCreated &);
public:
    hknpBSWorld * pWorld;  // 0x0
    bool bSuccess;  // 0x8
};

struct SetRagdollInWorldCacheValue {
private:
    SetRagdollInWorldCacheValue(const RagdollSystemUtils::SetRagdollInWorldCacheValue & aInWorld);
public:
    SetRagdollInWorldCacheValue(bool aInWorld) : InWorld(aInWorld), bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    RagdollSystemUtils::SetRagdollInWorldCacheValue & operator=(const RagdollSystemUtils::SetRagdollInWorldCacheValue &);
public:
    bool InWorld;  // 0x0
    bool bSuccess;  // 0x1
};

}  // namespace RagdollSystemUtils
