#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/tesglobal.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\FormComponents\\TESLeveledList.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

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

BGSDefaultObject EpicLootEpicKeyword("EpicLootEpicKeyword", 4,
    "This keyword is tagged on epic mods so that they only show up on calced Epic Loot with a fEpicLootEpicKeywordChance % chance.");

LEVELED_OBJECT::~LEVELED_OBJECT() {
    AutoMemContext memContext(MC_GAME_FORMS, true, BS_FILE, 59);
    delete pItemExtra;
}

TESLeveledList::TESLeveledList() : pLeveledListA(0), ucScriptListCount(0), ucBaseListCount(0), cChanceNone(0), cLLFlags(0),
    cMaxUseAllCount(0) {
    pScriptAddedListA = 0;
    pChanceGlobal = 0;
    pKeywordChanceA = 0;
}

TESLeveledList::~TESLeveledList() {
    TESLeveledList::ClearDataComponent();
}

void TESLeveledList::InitializeDataComponent() {
    pLeveledListA = 0;
    ucScriptListCount = 0;
    ucBaseListCount = 0;
    cChanceNone = 0;
    cLLFlags = 0;
    cMaxUseAllCount = 0;
    pScriptAddedListA = 0;
    pChanceGlobal = 0;
    pKeywordChanceA = 0;
}

unsigned char TESLeveledList::GetChanceNone() {
    if (pChanceGlobal)
        return static_cast<__int64>(pChanceGlobal->GetValue());
    return cChanceNone;
}

void TESLeveledList::SetChanceNone(unsigned char acChance) {
    cChanceNone = acChance;
}

bool TESLeveledList::GetCalcAllBelow() {
    if (cLLFlags & 1)
        return true;
    return false;
}

void TESLeveledList::SetCalcAllBelow(bool abAllBelow) {
    if (abAllBelow)
        cLLFlags |= 1;
    else
        cLLFlags &= 254;
}

bool TESLeveledList::GetMultCalc() {
    return (cLLFlags & 2) ? true : false;
}

void TESLeveledList::SetMultCalc(bool abVal) {
    if (abVal)
        cLLFlags |= 2;
    else
        cLLFlags &= 253;
}

bool TESLeveledList::GetUseAll() {
    return (cLLFlags & 4) ? true : false;
}

void TESLeveledList::SetUseAll(bool abVal) {
    if (abVal)
        cLLFlags |= 4;
    else
        cLLFlags &= 251;
}

void TESLeveledList::FreeLeveledList() {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, "..\\Shared\\FormComponents\\TESLeveledList.cpp", 203);
    delete[] pLeveledListA;
    pLeveledListA = nullptr;
    ucBaseListCount = 0;
    delete[] pScriptAddedListA;
    pScriptAddedListA = nullptr;
    ucScriptListCount = 0;
}

void TESLeveledList::AddScriptAddedLeveledObject(TESForm *apOwner, unsigned short asLevel, unsigned short asCount, TESForm *apForm) {
    AutoMemContext memContext(MC_GAME_FORMS, true, BS_FILE, 270);
    LEVELED_OBJECT *pAddLeveledObject = AddLeveledObject(asLevel, asCount, 0, apForm, 0);
    if (pAddLeveledObject) {
        AppendPointerToScriptAddedList(pAddLeveledObject);
        apOwner->AddChange(-2147483648);
    }
}

void TESLeveledList::MultiplyCounts(BSScrapArray<CALCED_OBJECT> &arCont, int aiCount) {
    for (unsigned int i = 0; i < arCont.QSize(); ++i)
        arCont[i].iCount *= aiCount;
}

void TESLeveledList::CombineCalcedObjects(BSScrapArray<CALCED_OBJECT> &arCont, const BSScrapArray<CALCED_OBJECT> &arInCont) {
    for (unsigned int i = 0; i < arInCont.QSize(); ++i)
        AddCalcedObject(arCont, arInCont[i].pObject, arInCont[i].iCount, &arInCont[i].ItemExtra, &arInCont[i].InstanceFilter,
            arInCont[i].pOverrideName);
}

void TESLeveledList::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (apLoadGameBuffer->GetChangeFlags().CheckFlags(0x80000000)) {
        if (ucScriptListCount > 0)
            RemoveAllScriptAddedLeveledObjects();
        unsigned char ucarraycount = 0;
        apLoadGameBuffer->LoadData(&ucarraycount, 1);
        while (ucarraycount) {
            --ucarraycount;
            unsigned short uslevel = 0;
            unsigned short uscount = 0;
            unsigned int iformID = 0;
            apLoadGameBuffer->LoadFormID(iformID);
            TESForm *pform = TESForm::GetFormByNumericID(iformID);
            apLoadGameBuffer->LoadData(&uscount, 2);
            apLoadGameBuffer->LoadData(&uslevel, 2);
            if (pform)
                AddScriptAddedLeveledObject(apLoadGameBuffer->GetForm(), uscount, uslevel, pform);
        }
    }
}

void TESLeveledList::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (apLoadGameBuffer->GetOldChangeFlags().CheckFlags(0x80000000))
        RemoveAllScriptAddedLeveledObjects();
}

void LEVELED_OBJECT::CopyFrom(const LEVELED_OBJECT &arObj) {
    pForm = arObj.pForm;
    sCount = arObj.sCount;
    sLevel = arObj.sLevel;
    cChanceNone = arObj.cChanceNone;
    pItemExtra = arObj.pItemExtra;
}

const INSTANCE_FILTER &INSTANCE_FILTER::operator=(const INSTANCE_FILTER &arSource) {
    uiLevelOverride = arSource.uiLevelOverride;
    cTierStartLevel = arSource.cTierStartLevel;
    cAltLevelsPerTier = arSource.cAltLevelsPerTier;
    arSource.KeywordChanceA.CopyTo<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>(KeywordChanceA);
    bEpic = arSource.bEpic;
    return *this;
}
