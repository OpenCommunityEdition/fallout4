#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/tesglobal.h"

SettingT<GameSettingCollection> fSpecialLootMinPCLevelBase("fEpicLootMinPCLevelBase", 0.0f);
SettingT<GameSettingCollection> fSpecialLootMinPCLevelMult("fEpicLootMinPCLevelMult", 0.5f);
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelBase("fEpicLootMinZoneLevelBase", 0.0f);
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelMult("fEpicLootMinZoneLevelMult", 0.5f);
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelBase("fEpicLootMaxPCLevelBase", 0.0f);
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelMult("fEpicLootMaxPCLevelMult", 1.0f);
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelBase("fEpicLootMaxZoneLevelBase", 0.0f);
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelMult("fEpicLootMaxZoneLevelMult", 1.5f);
SettingT<GameSettingCollection> fSpecialLootWeighting("fEpicLootWeighting", 4.0f);
SettingT<GameSettingCollection> iSpecialLootEpicKeywordChance("iEpicLootEpicKeywordChance", 20);
SettingT<GameSettingCollection> iDefaultLLKeywordChance("iDefaultLLKeywordChance", 50);

namespace {

SettingT<INISettingCollection> bShowLLRandomRolls("bShowLLRandomRolls:Debug", false);

}  // namespace

TESLeveledList::~TESLeveledList() {
    TESLeveledList::ClearDataComponent();
}

unsigned char TESLeveledList::GetChanceNone() {
    if (pChanceGlobal)
        return static_cast<__int64>(pChanceGlobal->GetValue());
    return cChanceNone;
}

void TESLeveledList::SetChanceNone(unsigned char acChance) {
    cChanceNone = acChance;
}

void TESLeveledList::SetCalcAllBelow(bool abAllBelow) {
    if (abAllBelow)
        cLLFlags |= 1;
    else
        cLLFlags &= 254;
}

void TESLeveledList::SetMultCalc(bool abVal) {
    if (abVal)
        cLLFlags |= 2;
    else
        cLLFlags &= 253;
}

void TESLeveledList::SetUseAll(bool abVal) {
    if (abVal)
        cLLFlags |= 4;
    else
        cLLFlags &= 251;
}

void TESLeveledList::MultiplyCounts(BSScrapArray<CALCED_OBJECT> &arCont, int aiCount) {
    for (unsigned int i = 0; i < arCont.QSize(); ++i)
        arCont[i].iCount *= aiCount;
}

void LEVELED_OBJECT::CopyFrom(const LEVELED_OBJECT &arObj) {
    pForm = arObj.pForm;
    sCount = arObj.sCount;
    sLevel = arObj.sLevel;
    cChanceNone = arObj.cChanceNone;
    pItemExtra = arObj.pItemExtra;
}
