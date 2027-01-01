#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSTESObjectWEAPBindings.cpp"
namespace GameScript { namespace { void mem_Weapon_Fire(BSScript::IVirtualMachine *, unsigned int, TESObjectWEAP *, TESObjectREFR *, TESAmmo *); }}

namespace GameScript { namespace {

TESAmmo *mem_Weapon_GetAmmo(BSScript::IVirtualMachine *, unsigned int, TESObjectWEAP *apSelf) {
    return apSelf->QAmmo(0);
}

}}  // namespace GameScript

namespace GameScript {

void BindTESObjectWEAPTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(TESObjectWEAP::uiTypeID, "Weapon");
}

void BindTESObjectWEAPToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 71);

    BIND_MEM(2, TESObjectWEAP, Weapon, Fire, void, TESObjectREFR *, TESAmmo *);
    BIND_MEM(0, TESObjectWEAP, Weapon, GetAmmo, TESAmmo *);
}

}  // namespace GameScript
