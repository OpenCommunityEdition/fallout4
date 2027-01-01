#include "game/ai/actor.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/bgsperk.local.h"

BGSPerkEntry::BGSPerkEntry() : cRank(0), cPriority(0) {}

BGSPerkEntry::~BGSPerkEntry() {}

void BGSPerkEntry::InitializeFromSaveData(PerkEntrySaveData *apSaveData) {
    cRank = apSaveData->cRank;
    cPriority = apSaveData->cPriority;
}

BGSAbilityPerkEntry::BGSAbilityPerkEntry() : pAbility(0) {}

BGSEntryPointPerkEntry::BGSEntryPointPerkEntry() : pFunctionData(0), pConditionsArray(0), pParent(0) {
    Data.cEntryPoint = 0;
    Data.cFunction = 0;
    Data.cNumConditions = 0;
}

namespace {

InitItemsPerkVisitor::InitItemsPerkVisitor(BGSPerk *apPerk) : pPerk(apPerk) {}

ApplyPerkVisitor::ApplyPerkVisitor(Actor *apActor, unsigned char acOldRank, unsigned char acNewRank) : pActor(apActor), cOldRank(acOldRank), cNewRank(acNewRank) {}

RemovePerkVisitor::RemovePerkVisitor(Actor *apActor) : pActor(apActor) {}

ApplyPerkEntryPointsVisitor::ApplyPerkEntryPointsVisitor(Actor *apActor, unsigned char acRank) : pActor(apActor), cRank(acRank) {}

}  // namespace

void BGSPerk::RevertPerk(Actor *apActor, unsigned char acRank) {
    if (acRank != 0) {
        if (acRank > 1)
            ApplyPerk(apActor, acRank, acRank - 1);
        else
            RemovePerk(apActor);
    }
}
