#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bindings/bgsscrollitembindings.local.h"
#include "shared/magic/scrollitem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSScrollItemBindings.cpp"
namespace GameScript { namespace { bool latentMem_Scroll_Cast(BSScript::IVirtualMachine *, unsigned int, ScrollItem *, TESObjectREFR *, TESObjectREFR *); }}

namespace GameScript { namespace {

bool ScrollCastFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType ScrollCastFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_SCROLL_CAST;
}

GameScript::ConcreteDelayFunctorFactory<ScrollCastFunctor, 22> sScrollCastFunctorFactory;

}}  // namespace GameScript

namespace GameScript {

void BindScrollItemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(ScrollItem::uiTypeID, "Scroll");
}

void BindScrollItemToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 183);

    BIND_LATENT_MEM(2, ScrollItem, Scroll, Cast, void, TESObjectREFR *, TESObjectREFR *);
    apVM->SetCallableFromTasklets("Scroll", "Cast", true);
}

}  // namespace GameScript
