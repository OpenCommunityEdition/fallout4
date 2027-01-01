#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSDefaultObject LightEquipSlot;
extern __declspec(thread) MEM_CONTEXT etMemContextS;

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

void TESObjectLIGH::UnClone3D(TESObjectREFR *pRequester) {
    AutoMemContext memContext(MC_GAME_REF, true, __FILE__, __LINE__);
    ClearRequesterHandle(pRequester);
}

void TESObjectLIGH::FixGravity(const NiPoint3 &arPoint3) {}

void TESObjectLIGH::FixGravityRecursive(NiNode *apNode, const NiPoint3 &arPoint3) {}

void TESObjectLIGH::SwitchLight(TESObjectREFR &arLight, bool abOff) {
    if (arLight.GetObjectReference()->GetFormTypeAsChar() == 34 && !BGSOpenCloseForm::SetOpenState(&arLight, abOff, false)) {
        if (abOff && arLight.HasLight())
            TaskQueueInterface::GetInstance()->QueueAddOrRemoveLight(arLight, false, false);
        else if (arLight.Get3D() && !arLight.HasLight())
            TaskQueueInterface::GetInstance()->QueueAddOrRemoveLight(arLight, true, false);
    }
}

void TESObjectLIGH::HandleOpenStart(TESObjectREFR *apREFR, TESObjectREFR *apREFR2, bool abValue) {
    if (apREFR)
        apREFR->RemoveLight(false);
}

void TESObjectLIGH::HandleCloseStart(TESObjectREFR *apREFR, TESObjectREFR *apREFR2, bool abValue) {
    if (apREFR && apREFR->Get3D())
        apREFR->AddLight();
}

void TESObjectLIGH::Update(const REFR_LIGHT &arLightData, TESObjectREFR *apRequester, float afDeltaTime) {
    Update(arLightData.spLight, apRequester, afDeltaTime);
}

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
