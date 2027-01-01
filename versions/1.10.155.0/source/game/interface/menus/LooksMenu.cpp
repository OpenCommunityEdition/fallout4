#include "bscore/bstevent.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/interface/menus/looksmenu.h"
#include "game/interface/menus/looksmenu.local.h"
#include "game/interface/uimessagedata.h"
#include "game/misc/chargenutils.h"
#include "game/misc/taskqueueinterface.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace LooksMenuUtils { extern TESObjectREFR *pTarget2; }
namespace LooksMenuUtils { extern TESObjectREFR *pTarget1; }
namespace BSFaceGenUtils { void AddBoneTint(TESObjectREFR *, int); }
namespace UserEvents { const BSFixedString &QLTrigger(); }
namespace UserEvents { const BSFixedString &QRTrigger(); }
namespace LooksMenuUtils { extern BGSChargenUtils *pChargenUtils[2]; }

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

}  // namespace LooksMenuUtils

bool LooksMenu::ShouldHandleEvent(const InputEvent *apEvent) {
    return (apEvent->QEventType() & ~0x4) == 0 || (apEvent->QEventType() == IET_MOUSE_MOVE &&
        !BSInputDeviceManager::QInstance().IsGamepadConnected());
}

BSEventNotifyControl LooksMenu::ProcessEvent(const ChargenCharacterUpdateEvent &arChargenCharacterUpdateEvent,
                                             BSTEventSource<ChargenCharacterUpdateEvent> *apTEventSource) {
    TaskQueueInterface::GetInstance()->QueueLooksMenuPick();
    return Continue;
}

namespace LooksMenuUtils {

ExitConfirmCallback::ExitConfirmCallback(bool *apChangesCanceled) : pChangesCanceled(apChangesCanceled) {}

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
