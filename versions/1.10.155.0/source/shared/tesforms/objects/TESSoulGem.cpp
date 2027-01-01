#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/objects/tessoulgem.h"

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

TESSoulGem::~TESSoulGem() {
    TESObjectMISC::ClearData();
}

void TESSoulGem::InitializeData() {
    pLinkedSoulGem = 0;
    cCurrentSoul = 0;
    cSoulCapacity = 0;
    TESForm::InitializeData();
}
