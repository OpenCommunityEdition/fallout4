#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "game/ai/movement/playercontrols.h"
#include "game/audio/tesaudio.h"
#include "game/interface/menus/dialoguemenu.h"
#include "scaleform/gfx/gfx_player.h"

namespace HUDMode { const HUDModeType &QDialogueMode(); }
namespace SendHUDMessage { void PopHudMode(const HUDModeType &arHUDMode); }
namespace SendHUDMessage { void SetHUDMode(const HUDModeType &arHUDMode, bool aPush); }

SettingT<INISettingCollection> fDialogueScreenDivider("fDialogueScreenDivider:Dialogue", 0.2f);
SettingT<INISettingCollection> fDialogueScreenBottomDivider("fDialogueScreenBottomDivider:Dialogue", 0.1f);
SettingT<INISettingCollection> fDialogueMaxCursorLookSpeed("fDialogueMaxCursorLookSpeed:Dialogue", 10.0f);
SettingT<INISettingCollection> bUseDialogueCursor("bUseDialogueCursor:Dialogue", true);
SettingT<INISettingCollection> iDialogueSC_Easy_TintR("iDialogueSC_Easy_TintR:Interface", 240);
SettingT<INISettingCollection> iDialogueSC_Easy_TintG("iDialogueSC_Easy_TintG:Interface", 255);
SettingT<INISettingCollection> iDialogueSC_Easy_TintB("iDialogueSC_Easy_TintB:Interface", 57);
SettingT<INISettingCollection> iDialogueSC_Easy_GlowR("iDialogueSC_Easy_GlowR:Interface", 125);
SettingT<INISettingCollection> iDialogueSC_Easy_GlowG("iDialogueSC_Easy_GlowG:Interface", 73);
SettingT<INISettingCollection> iDialogueSC_Easy_GlowB("iDialogueSC_Easy_GlowB:Interface", 45);
SettingT<INISettingCollection> iDialogueSC_Med_TintR("iDialogueSC_Med_TintR:Interface", 240);
SettingT<INISettingCollection> iDialogueSC_Med_TintG("iDialogueSC_Med_TintG:Interface", 164);
SettingT<INISettingCollection> iDialogueSC_Med_TintB("iDialogueSC_Med_TintB:Interface", 22);
SettingT<INISettingCollection> iDialogueSC_Med_GlowR("iDialogueSC_Med_GlowR:Interface", 139);
SettingT<INISettingCollection> iDialogueSC_Med_GlowG("iDialogueSC_Med_GlowG:Interface", 58);
SettingT<INISettingCollection> iDialogueSC_Med_GlowB("iDialogueSC_Med_GlowB:Interface", 14);
SettingT<INISettingCollection> iDialogueSC_Hard_TintR("iDialogueSC_Hard_TintR:Interface", 238);
SettingT<INISettingCollection> iDialogueSC_Hard_TintG("iDialogueSC_Hard_TintG:Interface", 86);
SettingT<INISettingCollection> iDialogueSC_Hard_TintB("iDialogueSC_Hard_TintB:Interface", 55);
SettingT<INISettingCollection> iDialogueSC_Hard_GlowR("iDialogueSC_Hard_GlowR:Interface", 124);
SettingT<INISettingCollection> iDialogueSC_Hard_GlowG("iDialogueSC_Hard_GlowG:Interface", 12);
SettingT<INISettingCollection> iDialogueSC_Hard_GlowB("iDialogueSC_Hard_GlowB:Interface", 6);

DialogueMenu::~DialogueMenu() {
    if (&ControlMap::QInstance() && CurrentContext != UserEvents::ICI_NONE)
        ControlMap::QInstance().PopInputContext(CurrentContext);
    SendHUDMessage::PopHudMode(HUDMode::QDialogueMode());
    spInputLayer = 0;
    TESAudio::DisableCategoryDucking(TESAudio::DIALOGUE_MENU);
    if (&PlayerControls::QInstance())
        PlayerControls::QInstance().SetCameraAutoRotation(0.0f, 0.0f);
}

void DialogueMenu::SetIsLookingAtSpeaker(bool aIsLookingAtPlayer) {
    if (IsLookingAtPlayer != aIsLookingAtPlayer) {
        IsLookingAtPlayer = aIsLookingAtPlayer;
        MenuObj.Invoke(aIsLookingAtPlayer ? "EnableMenu" : "DisableMenu", 0, 0, 0);
        SendHUDMessage::SetHUDMode(HUDMode::QDialogueMode(), IsLookingAtPlayer);
        UpdateInputContext();
    }
}

void DialogueMenu::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("registerObjects", 0);
    MapCodeMethodToASFunction("onButtonRelease", 1);
    MapCodeMethodToASFunction("OnSpeechChallengeAnimComplete", 2);
}

bool DialogueMenu::ShouldHandleEvent(const InputEvent *apEvent) {
    return IMenu::ShouldHandleEvent(apEvent) || (apEvent->QEventType() == IET_CURSOR_MOVE &&
        !BSInputDeviceManager::QInstance().QUsingGamepad());
}
