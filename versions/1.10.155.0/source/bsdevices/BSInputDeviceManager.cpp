#include "bsdevices/bsgamepaddevice.h"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputdevice.h"
#include "bsdevices/bsinputdevicemanager.h"
#include "bsdevices/bskeyboarddevice.h"
#include "bsdevices/bsmousedevice.h"
#include "bsdevices/bsvirtualkeyboarddevice.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"

namespace Rumble { void Update(float); }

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
