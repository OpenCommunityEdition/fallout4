#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/testexture.h"
#include "shared/formcomponents/tesvalueform.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

NiLight *FindLight(NiNode *apNode);
extern BGSDefaultObject LightEquipSlot;
#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Objects\\TESLight.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
BaseFormComponent *GetComponentsTESObjectLIGH(TESForm *, unsigned int);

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

BGSDefaultObject LightBoxLink_DO("LightBoxLink_DO", 4, "Keyword for linking a light to a light box");
BGSDefaultObject LightEquipSlot("Light Equip Slot", 124, "Default Equip Slot for lights");

namespace {

RegisterComponentAccessFunction TESObjectLIGHregister(34, GetComponentsTESObjectLIGH);

}  // namespace

TESObjectLIGH::~TESObjectLIGH() {
}

const char *TESObjectLIGH::GetFlickerEffectText() {
    if (GetFlicker())
        return "Flicker";
    if (GetFlickerSlow())
        return "Flicker Slow";
    if (GetPulse())
        return "Pulse";
    if (GetPulseSlow())
        return "Pulse Slow";
    return "None";
}

void TESObjectLIGH::UnClone3D(TESObjectREFR *pRequester) {
    AutoMemContext memContext(MC_GAME_REF, true, BS_FILE, 737);
    ClearRequesterHandle(pRequester);
}

void TESObjectLIGH::FixGravity(const NiPoint3 &arPoint3) {}

void TESObjectLIGH::FixGravityRecursive(NiNode *apNode, const NiPoint3 &arPoint3) {}

NiLight *FindLight(NiNode *apNode) {
    NiLight *plight = 0;
    if (!apNode)
        return 0;
    for (unsigned int n = 0; n < apNode->GetArrayCount() && !plight; ++n) {
        NiAVObject *child = apNode->GetAt(n);
        if (child) {
            NiPointer<NiAVObject> spchild(child);
            if (child->IsNode()) {
                plight = FindLight(static_cast<NiNode *>(child));
            } else {
                for (const NiRTTI *pkTmp = child->GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
                    if (pkTmp == &NiLight::ms_RTTI)
                        return static_cast<NiLight *>(child);
                }
            }
        }
    }
    return plight;
}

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
