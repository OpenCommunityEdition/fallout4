#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"

extern BGSDefaultObject LightEquipSlot;

namespace ATTENUATION_SETTINGS {

SettingT<INISettingCollection> eLinearMethod("uLinearMethod:bLightAttenuation", 1u);
SettingT<INISettingCollection> eQuadraticMethod("uQuadraticMethod:bLightAttenuation", 2u);
SettingT<INISettingCollection> fLinearValue("fLinearValue:bLightAttenuation", 3.0f);
SettingT<INISettingCollection> fQuadraticValue("fQuadraticValue:bLightAttenuation", 16.0f);
SettingT<INISettingCollection> fConstantValue("fConstantValue:bLightAttenuation", 0.0f);
SettingT<INISettingCollection> bOutQuadInLin("bOutQuadInLin:bLightAttenuation", false);
SettingT<INISettingCollection> fLinearRadiusMult("fLinearRadiusMult:bLightAttenuation", 1.0f);
SettingT<INISettingCollection> fQuadraticRadiusMult("fQuadraticRadiusMult:bLightAttenuation", 1.0f);

}  // namespace ATTENUATION_SETTINGS

void TESObjectLIGH::FixGravity(const NiPoint3 &arPoint3) {}

void TESObjectLIGH::InitializeGlowLight(Actor *apActor) {}

void TESObjectLIGH::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
    TESValueForm::SaveGame(apSaveGameBuffer);
}

void TESObjectLIGH::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::LoadGame(apLoadGameBuffer);
    TESValueForm::LoadGame(apLoadGameBuffer);
}

BGSEquipSlot *TESObjectLIGH::GetEquipSlot(const TBO_InstanceData *apTBO_InstanceData) const {
    return static_cast<BGSEquipSlot *>(LightEquipSlot.QForm());
}

void TESObjectLIGH::SetEquipSlot(BGSEquipSlot *apEquipSlot) {}

float TESObjectLIGH::GetDesirability(TBO_InstanceData *apTBO_InstanceData, const TESForm *apForm) const {
    return 100.0f;
}
