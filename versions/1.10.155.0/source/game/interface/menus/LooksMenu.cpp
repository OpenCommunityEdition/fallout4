#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/gameenums.h"
#include "game/interface/menus/looksmenu.h"
#include "game/interface/menus/looksmenu.local.h"
#include "game/interface/uimessagedata.h"
#include "game/misc/chargenutils.h"
#include "game/misc/taskqueueinterface.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/facegen/bsfacegenutils.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "Interface\\Menus\\LooksMenu.cpp"
namespace BSFaceGenUtils { void AddBoneTint(TESObjectREFR *apRefObject, int aiRegion); }
namespace EyeTrackingService { extern bool bLookAtCamera; }
namespace LooksMenuUtils { extern TESObjectREFR *pTarget1; }
namespace LooksMenuUtils { extern TESObjectREFR *pTarget2; }
extern SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateLong;
extern SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateShort;
static BSFixedString BodyCameraRotationSC;
namespace LooksMenuUtils { extern BGSChargenUtils *pChargenUtils[2]; }
namespace BSFaceGenUtils { void AddBoneTint(TESObjectREFR *, int); }
namespace UserEvents { const BSFixedString &QLTrigger(); }
namespace UserEvents { const BSFixedString &QRTrigger(); }

SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateShort("fLooksMenuDirectionRepeatRateShort:Interface", 0.05f);
SettingT<INISettingCollection> fLooksMenuDirectionRepeatRateLong("fLooksMenuDirectionRepeatRateLong:Interface", 0.2f);
SettingT<INISettingCollection> fLooksMenuBoneTintPulseRate("fLooksMenuBoneTintPulseRate:Interface", 0.005f);
SettingT<INISettingCollection> fLooksMenuBoneTintColorR("fLooksMenuBoneTintColorR:Interface", 0.0f);
SettingT<INISettingCollection> fLooksMenuBoneTintColorG("fLooksMenuBoneTintColorG:Interface", 1.0f);
SettingT<INISettingCollection> fLooksMenuBoneTintColorB("fLooksMenuBoneTintColorB:Interface", 0.0f);
SettingT<INISettingCollection> fLooksMenuLookAtHeadOnGain("fLooksMenuLookAtHeadOnGain:Interface", 0.1f);
SettingT<INISettingCollection> fLooksMenuHeadTrackYawScale("fLooksMenuHeadTrackYawScale:Interface", 70.0f);
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchScale("fLooksMenuHeadTrackPitchScale:Interface", 70.0f);
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMin("fLooksMenuHeadTrackYawMin:Interface", -60.0f);
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMin("fLooksMenuHeadTrackPitchMin:Interface", -30.0f);
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMax("fLooksMenuHeadTrackYawMax:Interface", 60.0f);
SettingT<INISettingCollection> fLooksMenuHeadTrackPitchMax("fLooksMenuHeadTrackPitchMax:Interface", 30.0f);
SettingT<INISettingCollection> fLooksMenuBodyMouseScale("fLooksMenuBodyMouseScale:Interface", 0.001f);
SettingT<INISettingCollection> fLooksMenuHeadMouseYawScale("fLooksMenuHeadMouseYawScale:Interface", 0.11f);
SettingT<INISettingCollection> fLooksMenuHeadMousePitchScale("fLooksMenuHeadMousePitchScale:Interface", 0.11f);
SettingT<INISettingCollection> fLooksMenuHeadMouseSculptScale("fLooksMenuHeadMouseSculptScale:Interface", 0.1f);
SettingT<INISettingCollection> uMaxLooksMenuFaceUpdateRate("uMaxLooksMenuFaceUpdateRate:Interface", 100u);
SettingT<GameSettingCollection> sFaceRegionMaskMale("sFaceRegionMaskMale", "Interface\\CharacterGen\\MaleHeadMask.dds");
SettingT<GameSettingCollection> sFaceRegionMaskFemale("sFaceRegionMaskFemale", "Interface\\CharacterGen\\FemaleHeadMask.dds");
SettingT<INISettingCollection> fGamepadCursorSpeedLooksMenu_G("fGamepadCursorSpeedLooksMenu_G:Interface", 650.0f);

namespace LooksMenuUtils {

void ClearCachedCharGenData() {
    if (pChargenUtils[0])
        pChargenUtils[0]->UnloadAllPresetTextures();
    if (pChargenUtils[1])
        pChargenUtils[1]->UnloadAllPresetTextures();
}

void ResetLooksMenuUtilsOnModGameReset() {
    if (pChargenUtils[0])
        pChargenUtils[0]->UnloadAllPresetTextures();
    if (pChargenUtils[1])
        pChargenUtils[1]->UnloadAllPresetTextures();
    BSFaceGenManager::QInstance().UnloadAllCachedModelMeshData();
    delete pChargenUtils[0];
    delete pChargenUtils[1];
    pChargenUtils[1] = pChargenUtils[0] = 0;
}

}  // namespace LooksMenuUtils

UI_MESSAGE_RESULTS LooksMenu::ProcessMessage(UIMessage &arMessage) {
    switch (arMessage.QType()) {
    case UIMT_RESHOW: {
        Scaleform::GFx::Value confirmClose(false);
        MenuObj.SetMember("confirmClose", confirmClose);
        break;
    }
    case UIMT_HIDE:
        BSFaceGenUtils::AddBoneTint(!uiSelectedCharacter ? LooksMenuUtils::pTarget1 : LooksMenuUtils::pTarget2, 0x7FFFFFFF);
        BSFaceGenManager::QInstance().ClearModelCache();
        EyeTrackingService::bLookAtCamera = false;
        break;
    }
    return IMenu::ProcessMessage(arMessage);
}

bool LooksMenu::ShouldHandleEvent(const InputEvent *apEvent) {
    return (apEvent->QEventType() & ~0x4) == 0 || (apEvent->QEventType() == IET_MOUSE_MOVE &&
        !BSInputDeviceManager::QInstance().IsGamepadConnected());
}

BSEventNotifyControl LooksMenu::ProcessEvent(const ChargenCharacterUpdateEvent &arChargenCharacterUpdateEvent,
                                             BSTEventSource<ChargenCharacterUpdateEvent> *apTEventSource) {
    TaskQueueInterface::GetInstance()->QueueLooksMenuPick();
    return Continue;
}

void LooksMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("ConfirmAndCloseMenu", 0);
    MapCodeMethodToASFunction("ChangeSex", 1);
    MapCodeMethodToASFunction("ChangeCharacterPreset", 2);
    MapCodeMethodToASFunction("HighlightBoneRegion", 3);
    MapCodeMethodToASFunction("ClearBoneRegionTint", 4);
    MapCodeMethodToASFunction("ChangeBoneRegionAxis", 5);
    MapCodeMethodToASFunction("ChangeBoneRegionMorphSlider", 6);
    MapCodeMethodToASFunction("ChangePreset", 7);
    MapCodeMethodToASFunction("ChangePresetIntensity", 8);
    MapCodeMethodToASFunction("GetLastCharacterPreset", 9);
    MapCodeMethodToASFunction("StartBodyEdit", 10);
    MapCodeMethodToASFunction("EndBodyEdit", 11);
    MapCodeMethodToASFunction("SetSculptMode", 12);
    MapCodeMethodToASFunction("SetFeatureMode", 13);
    MapCodeMethodToASFunction("SetBumpersRepeat", 14);
    MapCodeMethodToASFunction("ChangeBeard", 15);
    MapCodeMethodToASFunction("ChangeHairStyle", 16);
    MapCodeMethodToASFunction("ChangeHairColor", 17);
    MapCodeMethodToASFunction("ChangeColor", 18);
    MapCodeMethodToASFunction("GetStepperMax", 19);
    MapCodeMethodToASFunction("GetStepperCurrent", 20);
    MapCodeMethodToASFunction("NotifyForWittyBanter", 21);
    MapCodeMethodToASFunction("SetHairHighlight", 22);
    MapCodeMethodToASFunction("CreateUndoPoint", 23);
    MapCodeMethodToASFunction("UndoLastAction", 24);
    MapCodeMethodToASFunction("CreateSavePoint", 25);
    MapCodeMethodToASFunction("LoadLastSave", 26);
    MapCodeMethodToASFunction("GetDetailIntensity", 27);
    MapCodeMethodToASFunction("SetDetailIntensity", 28);
    MapCodeMethodToASFunction("GetDetailColorCount", 29);
    MapCodeMethodToASFunction("GetDetailColor", 30);
    MapCodeMethodToASFunction("SetDetailColor", 31);
    MapCodeMethodToASFunction("ClearDetails", 32);
    MapCodeMethodToASFunction("ClearTemporaryDetail", 33);
    MapCodeMethodToASFunction("GetHasDetailsApplied", 34);
    MapCodeMethodToASFunction("GetFeatureData", 35);
    MapCodeMethodToASFunction("GetExtraGroupName", 36);
    MapCodeMethodToASFunction("ClearPickData", 37);
    MapCodeMethodToASFunction("WeightPointChange", 38);
}

namespace LooksMenuUtils {

ExitConfirmCallback::ExitConfirmCallback(bool *apChangesCanceled) : pChangesCanceled(apChangesCanceled) {}

}  // namespace LooksMenuUtils

void LooksMenuUtils::ExitConfirmCallback::operator()(char acButtonPressed) {
    AutoMemContext tempMemContext(MC_UI_SYSTEM, true, BS_FILE, 1373);
    if (pChangesCanceled)
        *pChangesCanceled = acButtonPressed != 0;
    if ((acButtonPressed == 1 && !pChangesCanceled) || acButtonPressed == 2)
        UIMessageQueue::QInstance().AddMessage(BSFixedString("LooksMenu"), UIMT_SHOW);
    else
        UIMessageQueue::QInstance().AddMessage(BSFixedString("LooksMenu"), UIMT_HIDE);
}

namespace LooksMenuUtils {

ChangePresetConfirmCallback::ChangePresetConfirmCallback(LooksMenu &arThisMenu, unsigned int aNewPresetIndex) : rThisMenu(arThisMenu),
                                                         NewPresetIndex(aNewPresetIndex) {}

void ChangePresetConfirmCallback::operator()(char acButtonPressed) {
    if (acButtonPressed == 0)
        rThisMenu.CommitCharacterPresetChange(NewPresetIndex);
}

}  // namespace LooksMenuUtils

void LooksMenu::ClearBoneRegionTint() {
    BSFaceGenUtils::AddBoneTint(uiSelectedCharacter == 0 ? LooksMenuUtils::pTarget1 : LooksMenuUtils::pTarget2, 0x7FFFFFFF);
}

void LooksMenu::ChangePresetIntensity(unsigned int auiRegionID, float afNewIntensity) {
    AIProcess *process = LooksMenuUtils::pChargenUtils[uiSelectedCharacter]->QActor().GetCurrentAIProcess();
    unsigned int uidelayedSave = QueuedSave.Type != BGSChargenUtils::UNDO_NONE;
    if (process->QFaceGenLoadPending() || uidelayedSave) {
        QueuedPresetIntensityChange[uidelayedSave].fIntensity = afNewIntensity;
        QueuedPresetIntensityChange[uidelayedSave].uiRegion = auiRegionID;
    } else {
        unsigned int uiactivePreset = 0;
        LooksMenuUtils::pChargenUtils[uiSelectedCharacter]->GetFacialMorphPresetValue(auiRegionID, uiactivePreset);
        LooksMenuUtils::pChargenUtils[uiSelectedCharacter]->SetFacialMorphPresetValue(auiRegionID, uiactivePreset, afNewIntensity);
    }
}

void LooksMenu::MoveAroundBody(float aDelta) {
    TESObjectREFR *player = LooksMenuUtils::pTarget1->GetFormTypeAsChar() == ACHR_ID ? LooksMenuUtils::pTarget1 : 0;
    float frotation;
    player->GetGraphVariable(BodyCameraRotationSC, frotation);
    frotation += aDelta;
    if (frotation > 1.0f) {
        frotation = 1.0f;
    } else if (frotation < 0.0f)
        frotation = 0.0f;
    player->SetGraphVariable(BodyCameraRotationSC, frotation);
}

LooksInputRepeatHandler::LooksInputRepeatHandler() : fLongRepeatRate(fLooksMenuDirectionRepeatRateLong.uValue.f),
    fShortRepeatRate(fLooksMenuDirectionRepeatRateShort.uValue.f), SculptMode(false), FeatureMode(false), BumpersRepeat(true) {
    for (unsigned int i = 0; i < 3; ++i) {
        RepeatTimerA[i] = 0.0f;
        pLastEventA[i] = &BSFixedString::QEmptyString();
        ProcessInputEventA[i] = false;
    }
}

void LooksInputRepeatHandler::SetSculptMode(bool abVal) {
    if (SculptMode != abVal) {
        SculptMode = abVal;
        if (!abVal) {
            if (pLastEventA[0] == &UserEvents::QLTrigger() || pLastEventA[0] == &UserEvents::QRTrigger())
                pLastEventA[0] = &BSFixedString::QEmptyString();
            const BSFixedString &kEmptyString = BSFixedString::QEmptyString();
            ProcessInputEventA[1] = false;
            ProcessInputEventA[2] = false;
            pLastEventA[2] = &kEmptyString;
            pLastEventA[1] = &kEmptyString;
        }
    }
}

void LooksInputRepeatHandler::SetFeatureMode(bool abVal) {
    if (FeatureMode != abVal) {
        FeatureMode = abVal;
        if (!abVal) {
            if (pLastEventA[0] == &UserEvents::QLTrigger() || pLastEventA[0] == &UserEvents::QRTrigger())
                pLastEventA[0] = &BSFixedString::QEmptyString();
            const BSFixedString &kEmptyString = BSFixedString::QEmptyString();
            ProcessInputEventA[1] = false;
            pLastEventA[1] = &kEmptyString;
        }
    }
}
