#include "bsscript/bsscriptivirtualmachine.h"
#include "game/ai/actor.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bindings/bgsactorbindings.local.h"

namespace GameScript { namespace {

bool AttachAshPileFunctor::IsLatent() const {
    return false;
}

DelayFunctor::FunctorType AttachAshPileFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_ATTACH_ASH_PILE;
}

bool ResurrectFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ResurrectFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_RESURRECT;
}

bool MoveToPackLocFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType MoveToPackLocFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_MOVE_TO_PACK_LOC;
}

}}  // namespace GameScript

namespace GameScript {

void BindActorTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(Actor::uiTypeID, "Actor");
}

}  // namespace GameScript
