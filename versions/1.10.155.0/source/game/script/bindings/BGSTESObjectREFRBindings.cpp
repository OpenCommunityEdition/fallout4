#include "bsmain/xinisetting.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bindings/bgstesobjectrefrbindings.local.h"

namespace {

SettingT<INISettingCollection> fMinPlayerMoveToDistForLoadScreen("fMinPlayerMoveToDistForLoadScreen:General", 128.0f);

}  // namespace

namespace GameScript { namespace {

bool AddItemFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType AddItemFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_ADD_ITEM;
}

bool RemoveItemFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType RemoveItemFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_REMOVE_ITEM;
}

bool RemoveComponentFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType RemoveComponentFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_REMOVE_COMPONENT;
}

bool DropRefFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType DropRefFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DROP_REF;
}

bool MoveToBaseFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType MoveToFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_MOVE_TO;
}

DelayFunctor::FunctorType MoveToOwnEditorLocFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_MOVE_TO_OWN_EDITOR_LOC;
}

DelayFunctor::FunctorType MoveToNearestNavmeshLocFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_MOVE_TO_NEAREST_NAVMESH;
}

bool DamageObjectFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType DamageObjectFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DAMAGE_OBJECT;
}

bool EnableFunctor::WantsRequeue() const {
    return (ucFlags & FLAG_WAITING_FOR_FADE) != 0 || (ucFlags & FLAG_WAITING_FOR_3D) != 0;
}

DelayFunctor::FunctorType EnableFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_ENABLE;
}

bool EnableFunctor::QWaitingForFade() const {
    return (ucFlags & 1) != 0;
}

bool EnableFunctor::QWaitingFor3D() const {
    return ((ucFlags >> 2) & 1) != 0;
}

bool DisableFunctor::WantsRequeue() const {
    return (ucFlags & FLAG_WAITING_FOR_FADE) != 0 || (ucFlags & FLAG_WAITING_FOR_DISABLE) != 0;
}

DelayFunctor::FunctorType DisableFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DISABLE;
}

bool DisableFunctor::QWaitingForFade() const {
    return (ucFlags & 1) != 0;
}

bool DisableFunctor::QWaitingForDisable() const {
    return ((ucFlags >> 2) & 1) != 0;
}

void DisableFunctor::SetWaitingForDisable(bool aValue) {
    if (aValue)
        ucFlags |= FLAG_WAITING_FOR_DISABLE;
    else
        ucFlags &= ~FLAG_WAITING_FOR_DISABLE;
}

bool DeleteFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType DeleteFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DELETE;
}

bool NonLatentDeleteFunctor::IsLatent() const {
    return false;
}

DelayFunctor::FunctorType NonLatentDeleteFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_NON_LATENT_DELETE;
}

DelayFunctor::FunctorType SetPositionFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SET_POSITION;
}

DelayFunctor::FunctorType SetAngleFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SET_ANGLE;
}

bool DropObjectFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType DropObjectFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_DROP_OBJECT;
}

bool ForceAddRemoveRagdollFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ForceAddRemoveRagdollFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_ADD_REMOVE_RAGDOLL;
}

bool ApplyHavokImpulseFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ApplyHavokImpulseFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_APPLY_HAVOK_IMPULSE;
}

bool ResetFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ResetFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_RESET_REFR;
}

bool WaitFor3DFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType WaitFor3DFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_WAIT_FOR_3D;
}

bool WaitForResourceRecalcFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType WaitForResourceRecalcFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_WAIT_FOR_RESOURCE_RECALC;
}

bool ClearDestructionFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ClearDestructionFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_CLEAR_DESTRUCTION;
}

bool SetScaleFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType SetScaleFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SET_SCALE;
}

bool SetMotionTypeFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType SetMotionTypeFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SET_MOTION_TYPE;
}

}}  // namespace GameScript

namespace GameScript {

void BindTESObjectREFRTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &apVM) {
    apVM->RegisterObjectType(64, "ObjectReference");
}

}  // namespace GameScript
