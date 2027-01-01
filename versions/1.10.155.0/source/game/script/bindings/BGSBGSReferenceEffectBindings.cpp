#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/world/bgsreferenceeffect.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSReferenceEffectBindings.cpp"
namespace GameScript { namespace { void mem_VisualEffect_Play(BSScript::IVirtualMachine *, unsigned int, BGSReferenceEffect *, TESObjectREFR *, float, TESObjectREFR *); }}
namespace GameScript { namespace { void mem_VisualEffect_Stop(BSScript::IVirtualMachine *, unsigned int, BGSReferenceEffect *, TESObjectREFR *); }}

namespace GameScript {

void BindBGSReferenceEffectTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSReferenceEffect::uiTypeID, "VisualEffect");
}

void BindBGSReferenceEffectToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 102);

    BIND_MEM(3, BGSReferenceEffect, VisualEffect, Play, void, TESObjectREFR *, float, TESObjectREFR *);
    BIND_MEM(1, BGSReferenceEffect, VisualEffect, Stop, void, TESObjectREFR *);
}

}  // namespace GameScript
