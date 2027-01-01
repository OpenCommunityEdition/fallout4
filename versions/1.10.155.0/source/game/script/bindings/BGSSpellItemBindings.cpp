#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/ai/actor.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bindings/bgsspellitembindings.local.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSSpellItemBindings.cpp"
namespace GameScript { namespace { bool latentMem_Spell_Cast(BSScript::IVirtualMachine *, unsigned int, SpellItem *, TESObjectREFR *, TESObjectREFR *); }}
namespace GameScript { namespace { bool latentMem_Spell_RemoteCast(BSScript::IVirtualMachine *, unsigned int, SpellItem *, TESObjectREFR *, Actor *, TESObjectREFR *); }}

namespace GameScript { namespace {

bool CastFunctor::IsLatent() const {
    return true;
}

DelayFunctor::FunctorType CastFunctor::GetType() const {
    return DelayFunctor::FUNCTOR_CAST;
}

GameScript::ConcreteDelayFunctorFactory<CastFunctor, 21> sCastFunctorFactory;

}}  // namespace GameScript

namespace GameScript {

void BindSpellItemTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(SpellItem::uiTypeID, "Spell");
}

void BindSpellItemToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 233);

    BIND_LATENT_MEM(2, SpellItem, Spell, Cast, void, TESObjectREFR *, TESObjectREFR *);
    apVM->SetCallableFromTasklets("Spell", "Cast", true);
    BIND_LATENT_MEM(3, SpellItem, Spell, RemoteCast, void, TESObjectREFR *, Actor *, TESObjectREFR *);
    apVM->SetCallableFromTasklets("Spell", "RemoteCast", true);
    BIND_INLINE_MEM_0(SpellItem, Spell, IsHostile, bool, return apSelf->IsHostile());
}

}  // namespace GameScript
