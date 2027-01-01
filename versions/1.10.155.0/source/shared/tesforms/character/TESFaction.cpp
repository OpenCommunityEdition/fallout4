#include <float.h>
#include "game/ai/aitimer.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/misc/calendar.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesfaction.local.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern TESObjectDOOR *pJailMarker;
extern NiPointer<PlayerCharacter> pPlayer;

SettingT<GameSettingCollection> iDaysToRespawnVendor("iDaysToRespawnVendor", 1);

TESFaction::~TESFaction() {
    TESFaction::ClearData();
}

void TESFaction::SetFlag(unsigned int aiFlag, bool abVal) {
    if (abVal)
        data.iFlags |= aiFlag;
    else
        data.iFlags &= ~aiFlag;
    AddChange(2);
}

int TESFaction::GetFactionReaction(TESFaction *pFaction) {
    return GetReaction(pFaction);
}

void TESFaction::SetFactionReaction(TESFaction *pFaction, int reaction) {
    SetReaction(pFaction, reaction);
    AddChange(4);
}

void TESFaction::ModFactionReaction(TESFaction *pFaction, int reaction) {
    ModReaction(pFaction, reaction);
    AddChange(4);
}

void TESFaction::SetFactionFightReaction(TESFaction *apFaction, int aiFightReaction) {
    SetFightReaction(apFaction, aiFightReaction);
    AddChange(4);
}

FIGHT_REACTION TESFaction::GetFactionFightReaction(TESFaction *apFaction) {
    return GetFactionCombatRelation(apFaction);
}

void TESFaction::SetUpResistArrestTimeStamp() {
    fResistArrestTimeStamp = AITimer::QTimer();
    ProcessLists::QInstance().AlertGuardsToPlayerResistingArrest(this);
    AddChange(-2147483648);
}

void TESFaction::RemoveResistArrestTimeStamp() {
    fResistArrestTimeStamp = -FLT_MAX;
}

namespace {

ReactionsFunctor::ReactionsFunctor(TESFaction &arFaction) : rFaction(arFaction) {}

}  // namespace

void TESFaction::AddMinorCrime(int aiCount) {
    iMinorCrime += aiCount;
    AddChange(-2147483648);
}

void TESFaction::AddMajorCrime(int aiCount) {
    iMajorCrime += aiCount;
    AddChange(-2147483648);
}

void TESFaction::SetMinorCrime(int aiCount) {
    iMinorCrime = aiCount;
    AddChange(-2147483648);
}

void TESFaction::SetMajorCrime(int aiCount) {
    iMajorCrime = aiCount;
    AddChange(-2147483648);
}

void TESFaction::SetJailMarker(TESObjectREFR *apJailMarker) {
    CrimeData.pFactionJailMarker = apJailMarker;
    if (apJailMarker)
        CrimeData.pFactionJailMarker = apJailMarker->GetObjectReference() != pJailMarker ? 0 : apJailMarker;
}

bool TESFaction::IsFactionInCrimeGroup(TESFaction *apFaction) const {
    return CrimeData.pCrimeGroup && CrimeData.pCrimeGroup->GetItemIndex(apFaction) >= 0;
}

void TESFaction::SetPCAnEnemy(bool abVal, bool abClearCrime) {
    if (abVal)
        data.iFlags |= 8;
    else
        data.iFlags &= ~0x8;
    AddChange(2);
    if (abVal) {
        fPCEnemyFlagTimeStamp = Calendar::QInstance().GetDaysPassedExact() * 24.0f;
        AddChange(-2147483648);
    } else if (abClearCrime)
        ProcessLists::QInstance().RemoveCrimeFactionCrime(this);
    pPlayer->ClearCachedFactionFightReaction(true);
}
