#include "bscore/bstsingleton.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/objects/tessoulgem.h"

extern SettingT<GameSettingCollection> sNone;

SettingT<GameSettingCollection> TESSoulGem::sSoulLevelNamePetty("sSoulLevelNamePetty", "Petty");
SettingT<GameSettingCollection> TESSoulGem::sSoulLevelNameLesser("sSoulLevelNameLesser", "Lesser");
SettingT<GameSettingCollection> TESSoulGem::sSoulLevelNameCommon("sSoulLevelNameCommon", "Common");
SettingT<GameSettingCollection> TESSoulGem::sSoulLevelNameGreater("sSoulLevelNameGreater", "Greater");
SettingT<GameSettingCollection> TESSoulGem::sSoulLevelNameGrand("sSoulLevelNameGrand", "Grand");
SettingT<GameSettingCollection> TESSoulGem::iSoulLevelValuePetty("iSoulLevelValuePetty", 250);
SettingT<GameSettingCollection> TESSoulGem::iSoulLevelValueLesser("iSoulLevelValueLesser", 500);
SettingT<GameSettingCollection> TESSoulGem::iSoulLevelValueCommon("iSoulLevelValueCommon", 1000);
SettingT<GameSettingCollection> TESSoulGem::iSoulLevelValueGreater("iSoulLevelValueGreater", 2000);
SettingT<GameSettingCollection> TESSoulGem::iSoulLevelValueGrand("iSoulLevelValueGrand", 3000);

TESSoulGem::TESSoulGem() {
    SetFormType(SLGM_ID);
    pLinkedSoulGem = 0;
    cCurrentSoul = 0;
    cSoulCapacity = 0;
    TESForm::InitializeData();
}

TESSoulGem::~TESSoulGem() {
    TESObjectMISC::ClearData();
}

void TESSoulGem::InitializeData() {
    pLinkedSoulGem = 0;
    cCurrentSoul = 0;
    cSoulCapacity = 0;
    TESForm::InitializeData();
}

const char *TESSoulGem::GetSoulLevelName(SOUL_LEVEL aeVal) {
    const char *pretval = nullptr;
    switch (aeVal) {
    case SOUL_NONE:
        pretval = sNone.String();
        break;
    case SOUL_PETTY:
        pretval = sSoulLevelNamePetty.String();
        break;
    case SOUL_LESSER:
        pretval = sSoulLevelNameLesser.String();
        break;
    case SOUL_COMMON:
        pretval = sSoulLevelNameCommon.String();
        break;
    case SOUL_GREATER:
        pretval = sSoulLevelNameGreater.String();
        break;
    case SOUL_GRAND:
        pretval = sSoulLevelNameGrand.String();
        break;
    }
    return pretval;
}

BGSKeyword *TESSoulGem::GetDefaultKeyword() const {
    return static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_TYPEKEY_SLGM));
}
