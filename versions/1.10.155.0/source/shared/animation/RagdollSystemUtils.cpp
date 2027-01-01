#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bsiragdolldriver.h"
#include "bscore/bscoretypes.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/animation/ragdollsystemutils.h"

BSContainer::ForEachResult RagdollSystemUtils::HasRagdollFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr())
        bSuccess = bSuccess || aspGraph->HasRagdoll();
    return static_cast<BSContainer::ForEachResult>(!bSuccess);
}

BSContainer::ForEachResult RagdollSystemUtils::RemoveRagdollFromWorldFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    BShkbAnimationGraph *object = aspGraph.GetPtr();
    if (object)
        bSuccess = bSuccess || object->RemoveRagdollFromPhysicsWorld();
    return BSContainer::Continue;
}

BSContainer::ForEachResult RagdollSystemUtils::AddRagdollToWorldFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr())
        bSuccess = bSuccess || aspGraph->AddRagdollToPhysicsWorld();
    return BSContainer::Continue;
}

BSContainer::ForEachResult RagdollSystemUtils::SetPhysicsWorldFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph->SetPhysicsWorld(pWorld);
        bSuccess = true;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult RagdollSystemUtils::ResetRagdollFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph->ResetRagdoll();
        bSuccess = true;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult RagdollSystemUtils::InitRagdollFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph->InitRagdoll();
        bSuccess = true;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult RagdollSystemUtils::UpdateRagdollConstraints::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph->UpdateRagdollConstraints();
        bSuccess = true;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult RagdollSystemUtils::ChangeMotionOnAttachments::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph->ChangeMotionOnAttachments(eType);
        bSuccess = true;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult RagdollSystemUtils::SetRagdollGraphSyncFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    BShkbAnimationGraph *object = aspGraph.GetPtr();
    if (object) {
        object->SetRagdollTargetSync(bGraphSync);
        bSuccess = true;
    }
    return BSContainer::Continue;
}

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

BSContainer::ForEachResult RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph->RemoveAttachmentsFromWorld();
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
