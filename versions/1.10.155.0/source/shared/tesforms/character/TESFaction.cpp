#include <float.h>
#include "bscore/bssimplelist.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/misc/calendar.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesfaction.local.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\formcomponents\\TESTexture.h"
extern SettingT<GameSettingCollection> fResistArrestTimer;
extern TESObjectDOOR *pJailMarker;
extern NiPointer<PlayerCharacter> pPlayer;

SettingT<GameSettingCollection> iDaysToRespawnVendor("iDaysToRespawnVendor", 1);

TESFaction::~TESFaction() {
    TESFaction::ClearData();
}

int TESFaction::GetMaxRank() {
    int iIndex = -1;
    for (BSSimpleList<RANK_DATA *> *pList = GetRankDataList(); pList && !pList->IsEmpty(); pList = pList->GetNext())
        ++iIndex;
    return iIndex;
}

RANK_DATA *TESFaction::GetRankData(int aiRank) const {
    int iIndex = 0;
    RANK_DATA *pData = nullptr;
    for (const BSSimpleList<RANK_DATA *> *pList = &m_rankDataList; pList && !pList->IsEmpty() && !pData; pList = pList->GetNext()) {
        if (iIndex == aiRank)
            pData = pList->GetItem();
        ++iIndex;
    }
    return pData;
}

const char *TESFaction::GetRankName(int aiRank, SEX aiSex) const {
    return GetRankName(aiSex, GetRankData(aiRank));
}

const char *TESFaction::GetRankInsignia(int aiRank) {
    int iIndex = 0;
    BSFixedString *found = 0;
    for (BSSimpleList<RANK_DATA *> *pList = &m_rankDataList; pList; pList = pList->GetNext()) {
        if (pList->IsEmpty())
            break;
        if (found)
            break;
        if (iIndex == aiRank)
            found = reinterpret_cast<BSFixedString *>(pList->GetItem());
        ++iIndex;
    }
    if (found && found[3].QLength())
        return found[3].QString();
    return 0;
}

void TESFaction::SetRankInsignia(int aiRank, const char *apImageFile) {
    int iIndex = 0;
    BSFixedString *pRank = 0;
    BSSimpleList<RANK_DATA *> *pList = &m_rankDataList;
    while (pList) {
        BSSimpleList<RANK_DATA *> *next = pList->GetNext();
        if (pList->IsEmpty())
            break;
        if (pRank)
            break;
        if (iIndex == aiRank)
            pRank = reinterpret_cast<BSFixedString *>(pList->GetItem());
        ++iIndex;
        pList = next;
    }
    if (pRank) {
        AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 52);
        pRank[3] << apImageFile;
    }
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

bool TESFaction::IsPlayerResistingArrest() {
    if (fResistArrestTimeStamp == -FLT_MAX)
        return false;
    if (!(GetPCAnEnemy() && fResistArrestTimeStamp.ElapsedTime() < fResistArrestTimer.uValue.f)) {
        if (pPlayer->IsInCombatWithGuard())
            return true;
        fResistArrestTimeStamp.Clear();
        return false;
    }
    return true;
}

void TESFaction::SetUpResistArrestTimeStamp() {
    fResistArrestTimeStamp = AITimer::QTimer();
    ProcessLists::QInstance().AlertGuardsToPlayerResistingArrest(this);
    AddChange(-2147483648);
}

void TESFaction::RemoveResistArrestTimeStamp() {
    fResistArrestTimeStamp = -FLT_MAX;
}

void TESFaction::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::Revert(apLoadGameBuffer);
    if (apLoadGameBuffer->GetOldChangeFlags().CheckFlags(0x80000000)) {
        AITimeStamp fResist(-FLT_MAX);
        fPCEnemyFlagTimeStamp = FLT_MAX;
        iMajorCrime = 0;
        iMinorCrime = 0;
        fResistArrestTimeStamp = fResist;
    }
    bool bResetVendorData = apLoadGameBuffer->GetOldChangeFlags().CheckFlags(0x40000000);
    if (bResetVendorData)
        VendorData.uiLastDayReset = -1;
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
