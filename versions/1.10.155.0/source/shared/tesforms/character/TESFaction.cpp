#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesfaction.local.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern TESObjectDOOR *pJailMarker;

SettingT<GameSettingCollection> iDaysToRespawnVendor("iDaysToRespawnVendor", 1);

FIGHT_REACTION TESFaction::GetFactionFightReaction(TESFaction *apFaction) {
    return GetFactionCombatRelation(apFaction);
}

namespace {

ReactionsFunctor::ReactionsFunctor(TESFaction &arFaction) : rFaction(arFaction) {}

}  // namespace

void TESFaction::SetJailMarker(TESObjectREFR *apJailMarker) {
    CrimeData.pFactionJailMarker = apJailMarker;
    if (apJailMarker)
        CrimeData.pFactionJailMarker = apJailMarker->GetObjectReference() != pJailMarker ? 0 : apJailMarker;
}
