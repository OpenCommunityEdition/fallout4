#include "bsdevices/bsgamepaddevice.h"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputdevice.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bskeyboarddevice.h"
#include "bsdevices/bsmousedevice.h"
#include "bsdevices/bsvirtualkeyboarddevice.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"

extern SettingT<INIPrefSettingCollection> bGamepadEnable_G;
namespace Rumble { void Update(float); }
extern SettingT<INISettingCollection> iGamepadLight_PowerArmorLightR;
extern SettingT<INISettingCollection> iGamepadLight_PowerArmorLightG;
extern SettingT<INISettingCollection> iGamepadLight_PowerArmorLightB;
extern SettingT<INISettingCollection> iGamepadLight_PowerArmorR;
extern SettingT<INISettingCollection> iGamepadLight_PowerArmorG;
extern SettingT<INISettingCollection> iGamepadLight_PowerArmorB;
extern SettingT<INISettingCollection> iGamepadLight_PipboyLightR;
extern SettingT<INISettingCollection> iGamepadLight_PipboyLightG;
extern SettingT<INISettingCollection> iGamepadLight_PipboyLightB;

SettingT<INIPrefSettingCollection> bGamepadEnable_G("bGamepadEnable:General", true);
SettingT<INISettingCollection> bUseDebugGamepad("bUseDebugGamepad:General", false);
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightR("uiPowerArmorLightR:GamepadLight", 255u);
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightG("uiPowerArmorLightG:GamepadLight", 255u);
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightB("uiPowerArmorLightB:GamepadLight", 255u);
SettingT<INISettingCollection> iGamepadLight_PowerArmorR("uiPowerArmorR:GamepadLight", 255u);
SettingT<INISettingCollection> iGamepadLight_PowerArmorG("uiPowerArmorG:GamepadLight", 173u);
SettingT<INISettingCollection> iGamepadLight_PowerArmorB("uiPowerArmorB:GamepadLight", 0u);
SettingT<INISettingCollection> iGamepadLight_PipboyLightR("uiPipboyLightR:GamepadLight", 0u);
SettingT<INISettingCollection> iGamepadLight_PipboyLightG("uiPipboyLightG:GamepadLight", 255u);
SettingT<INISettingCollection> iGamepadLight_PipboyLightB("uiPipboyLightB:GamepadLight", 0u);

void BSInputDeviceManager::PollInputDevices(float afPollDelta) {
    if (bPollingEnabled) {
        for (unsigned int i = 0; i < 5; ++i) {
            if (pDevicesA[i])
                pDevicesA[i]->Poll(afPollDelta);
        }
        Rumble::Update(afPollDelta);
    }
}

void BSInputDeviceManager::DestroyInputDevices() {
    for (unsigned int i = 0; i < 5; ++i) {
        if (pDevicesA[i]) {
            pDevicesA[i]->Shutdown();
            delete pDevicesA[i];
            pDevicesA[i] = 0;
        }
    }
}

bool BSInputDeviceManager::GetButtonNameFromID(INPUT_DEVICE aeDevice, int aiButtonID, BSFixedStringCS &arOutName) const {
    return pDevicesA[aeDevice] && pDevicesA[aeDevice]->GetButtonNameFromID(aiButtonID, arOutName);
}

unsigned int BSInputDeviceManager::GetButtonIDFromName(INPUT_DEVICE aeDevice, const BSFixedStringCS &arButtonName) const {
    if (pDevicesA[aeDevice])
        return pDevicesA[aeDevice]->GetButtonIDFromName(arButtonName);
    return 0xFFFFFFFF;
}

bool BSInputDeviceManager::GetKeyCodeFromID(INPUT_DEVICE aeDevice, int aiButtonID, unsigned int &arOutCode) const {
    return pDevicesA[aeDevice] && pDevicesA[aeDevice]->GetKeyCodeFromID(aiButtonID, arOutCode);
}

bool BSInputDeviceManager::QUsingGamepad() const {
    return pDevicesA[2] && pDevicesA[2]->IsConnected();
}

BSGamepadDevice *BSInputDeviceManager::QGamepad() {
    return static_cast<BSGamepadDevice *>(pDevicesA[2]);
}

BSGamepadDevice *BSInputDeviceManager::QDebugGamepad() {
    return static_cast<BSGamepadDevice *>(pDevicesA[3]);
}

BSMouseDevice *BSInputDeviceManager::QMouse() {
    return static_cast<BSMouseDevice *>(pDevicesA[1]);
}

BSKeyboardDevice *BSInputDeviceManager::QKeyboard() {
    return static_cast<BSKeyboardDevice *>(pDevicesA[0]);
}

BSVirtualKeyboardDevice *BSInputDeviceManager::QVkeyboard() {
    return static_cast<BSVirtualKeyboardDevice *>(pDevicesA[4]);
}

bool BSInputDeviceManager::IsGamepadConnected() const {
    return pDevicesA[2] && pDevicesA[2]->IsConnected();
}

bool BSInputDeviceManager::IsDebugGamepadConnected() const {
    return pDevicesA[3] && pDevicesA[3]->IsConnected();
}

void BSInputDeviceManager::ClearInputState() {
    for (unsigned int i = 0; i < 5; ++i) {
        if (pDevicesA[i])
            pDevicesA[i]->ClearInputState();
    }
}

void BSInputDeviceManager::ProcessGamepadEnabledChange() {
    if (bValueQueued) {
        bGamepadEnable_G.uValue.b = bQueuedGamepadEnableValue;
        bValueQueued = false;
    }
}

void BSInputDeviceManager::ResolveInputDeviceLightStateColor(INPUT_DEVICE_LIGHT_STATE aeLightState, unsigned int (&aiColorA)[3]) {
    switch (aeLightState) {
    case DEVICE_LIGHT_STATE_POWER_ARMOR_LIGHT:
        aiColorA[0] = iGamepadLight_PowerArmorLightR.UInt();
        aiColorA[1] = iGamepadLight_PowerArmorLightG.UInt();
        aiColorA[2] = iGamepadLight_PowerArmorLightB.UInt();
        break;
    case DEVICE_LIGHT_STATE_POWER_ARMOR:
        aiColorA[0] = iGamepadLight_PowerArmorR.UInt();
        aiColorA[1] = iGamepadLight_PowerArmorG.UInt();
        aiColorA[2] = iGamepadLight_PowerArmorB.UInt();
        break;
    case DEVICE_LIGHT_STATE_PIPBOY_LIGHT:
        aiColorA[0] = iGamepadLight_PipboyLightR.UInt();
        aiColorA[1] = iGamepadLight_PipboyLightG.UInt();
        aiColorA[2] = iGamepadLight_PipboyLightB.UInt();
        break;
    }
}
