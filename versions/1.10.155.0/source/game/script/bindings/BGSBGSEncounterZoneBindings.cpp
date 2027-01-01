#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptarraywrapper.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/ai/actor.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/world/bgsencounterzone.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSEncounterZoneBindings.cpp"
namespace GameScript { namespace { int mem_EncounterZone_CountActors(BSScript::IVirtualMachine *, unsigned int, BGSEncounterZone *, BGSKeyword *, BGSKeyword *); }}
namespace GameScript { namespace { BSScript::ArrayWrapper<Actor *> mem_EncounterZone_GetActors(BSScript::IVirtualMachine *, unsigned int, BGSEncounterZone *, BGSKeyword *, BGSKeyword *); }}

namespace GameScript { namespace {

void mem_EncounterZone_Reset(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSEncounterZone *apSelf) {
    apSelf->SetDetachTime(0xFFFFFFFF);
    apSelf->SetZoneLevel(0);
}

}}  // namespace GameScript

namespace GameScript {

void BindBGSEncounterZoneTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSEncounterZone::uiTypeID, "EncounterZone");
}

void BindBGSEncounterZoneToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 129);

    BIND_MEM(2, BGSEncounterZone, EncounterZone, CountActors, int, BGSKeyword *, BGSKeyword *);
    BIND_MEM(2, BGSEncounterZone, EncounterZone, GetActors, BSScript::ArrayWrapper<Actor *>, BGSKeyword *, BGSKeyword *);
    BIND_MEM(0, BGSEncounterZone, EncounterZone, Reset, void);
}

}  // namespace GameScript
