#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptnativefunctionbinding.h"
#include "game/script/bgsgamescriptutils.h"
#include "shared/tesforms/character/bgslocalias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/bgslocation.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\script\\bindings\\BGSBGSLocAliasBindings.cpp"

namespace GameScript { namespace {

void mem_LocationAlias_Clear(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSLocAlias *apSelf) {
    TESQuest *pQuest = apSelf->QOwningQuest();
    if (pQuest) {
        if (apSelf->QOptional())
            pQuest->ClearLocAlias(apSelf);
        else
            LogAliasError(apSelf, "Cannot clear a non-optional alias", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

BGSLocation *mem_LocationAlias_GetLocation(BSScript::IVirtualMachine *, unsigned int, BGSLocAlias *apSelf) {
    TESQuest *pQuest = apSelf->QOwningQuest();
    if (pQuest)
        return pQuest->GetAliasedLoc(apSelf->QID());
    return 0;
}

void mem_LocationAlias_ForceLocationTo(BSScript::IVirtualMachine *apVM, unsigned int auiStackID, BGSLocAlias *apSelf,
                                       BGSLocation *apNewLocation) {
    if (apNewLocation) {
        TESQuest *pQuest = apSelf->QOwningQuest();
        if (pQuest)
            pQuest->ForceLocIntoAlias(apSelf->QID(), apNewLocation);
    } else {
        apVM->PostErrorToLogger("Cannot force the alias's location to a None location", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

}}  // namespace GameScript

namespace GameScript {

void BindBGSLocAliasTypeToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    apVM->RegisterObjectType(BGSLocAlias::uiTypeID, "LocationAlias");
}

void BindBGSLocAliasToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM) {
    AutoMemContext tempMemContext(MC_VM_GAME, true, BS_FILE, 83);

    BIND_MEM(0, BGSLocAlias, LocationAlias, Clear, void);
    apVM->SetCallableFromTasklets("LocationAlias", "Clear", true);
    BIND_MEM(0, BGSLocAlias, LocationAlias, GetLocation, BGSLocation *);
    apVM->SetCallableFromTasklets("LocationAlias", "GetLocation", true);
    BIND_MEM(1, BGSLocAlias, LocationAlias, ForceLocationTo, void, BGSLocation *);
    apVM->SetCallableFromTasklets("LocationAlias", "ForceLocationTo", true);
}

}  // namespace GameScript
