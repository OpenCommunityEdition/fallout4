#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bsiragdolldriver.h"
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/animation/ragdollsystemutils.h"

BSContainer::ForEachResult RagdollSystemUtils::EaseInRagdollConstraints::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph.GetPtr()->EaseInConstraints(fDuration);
        bSuccess = true;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult RagdollSystemUtils::SetUnlockedBoneConstraintsEnabledFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph.GetPtr()->SetConstraintsEnabledForUnlockedBones(bEnabled);
        bSuccess = true;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult RagdollSystemUtils::UpdateRagdollConstraintStateFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph.GetPtr()->UpdateRagdollConstraintState();
        bSuccess = true;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph.GetPtr()->RestoreOriginalMassInRagdoll();
        bSuccess = true;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult RagdollSystemUtils::GetRagdollPoseAABBFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph.GetPtr()->GetRagdollPoseAABB(rRagdollPoseAABB);
        bSuccess = true;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult RagdollSystemUtils::GetRagdollPhysicsWorldFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    BShkbAnimationGraph *target = aspGraph.GetPtr();
    if (target) {
        target->GetRagdollPhysicsWorld(pWorld, pbhkWorld);
        bSuccess = true;
    }
    return static_cast<BSContainer::ForEachResult>(!pWorld);
}

BSContainer::ForEachResult RagdollSystemUtils::RagdollInstanceCreated::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    BShkbAnimationGraph *object = aspGraph.GetPtr();
    if (object) {
        object->RagdollInstanceCreated(pWorld);
        bSuccess = true;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult RagdollSystemUtils::SetRagdollInWorldCacheValue::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph.GetPtr()->SetRagdollInWorldCacheValue(InWorld);
        bSuccess = true;
    }
    return BSContainer::Continue;
}
