#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bsdevices/bsgamepaddevice.h"
#include "bsdevices/bsinputdefines.h"
#include "bsdevices/bsinputdevice.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nisystem/nimemstream.h"

static const char GamepadString[295];
extern SettingT<INISettingCollection> uRepeatsUntilShort;
extern SettingT<INISettingCollection> fThumbstickRepeatLong;
extern SettingT<INISettingCollection> fThumbstickRepeatShort;
#undef BS_FILE
#define BS_FILE "BSGamepadDevice.cpp"

SettingT<INISettingCollection> fLThumbDeadzone_G("fLThumbDeadzone:Controls", 0.25f);
SettingT<INISettingCollection> fRThumbDeadzone_G("fRThumbDeadzone:Controls", 0.25f);
SettingT<INISettingCollection> fTriggerDeadzone_G("fTriggerDeadzone:Controls", 0.05f);
SettingT<INISettingCollection> fLThumbDeadzoneMax_G("fLThumbDeadzoneMax:Controls", 0.94f);
SettingT<INISettingCollection> fRThumbDeadzoneMax_G("fRThumbDeadzoneMax:Controls", 0.94f);
SettingT<INISettingCollection> fDirectionalDeadzone("fDirectionalDeadzone:Controls", 0.5f);
SettingT<INISettingCollection> fThumbstickRepeatShort("fThumbstickRepeatShort:Controls", 0.1f);
SettingT<INISettingCollection> fThumbstickRepeatLong("fThumbstickRepeatLong:Controls", 0.5f);
SettingT<INISettingCollection> uRepeatsUntilShort("uRepeatsUntilShort:Controls", 1u);

float BSGamepadDevice::FLerp(float x1, float x2, float y1, float y2, float value) {
    BSASSERT(59, y1 != y2, "FLerp: y1 must not equal y2");
    return (value - y1) / (y2 - y1) * (x2 - x1) + x1;
}

float BSGamepadDevice::FLerp01(float y1, float y2, float value) {
    float ratio = (value - y1) / (y2 - y1);
    if (ratio > 0.0f) {
        if (ratio >= 1.0f)
            return 1.0f;
    } else {
        ratio = 0.0f;
    }
    return ratio;
}

BSGamepadDevice::BSGamepadDevice() : iForceGamepadID(-1), bConnected(false), bListeningForInput(false) {
    eDeviceType = ID_GAMEPAD;
    _DeviceID = -1;
    NiMemStream stream(GamepadString, 295);
    LoadButtonInfoFromStream(stream);
}

void BSGamepadDevice::NormalizeThumbstickValue(int aiXHardware, int aiYHardware, float &arfXOut, float &arfYOut) const {
    float axis = aiXHardware * (1.0f / 32767.0f);
    if (axis > 1.0f) {
        axis = 1.0f;
    } else if (axis < -1.0f)
        axis = -1.0f;
    arfXOut = axis;
    axis = aiYHardware * (1.0f / 32767.0f);
    if (axis > 1.0f) {
        axis = 1.0f;
    } else if (axis < -1.0f)
        axis = -1.0f;
    arfYOut = axis;
}

float BSGamepadDevice::NormalizeTriggerValue(int aiValue, float afDeadZoneThreshold) const {
    if (static_cast<float>(aiValue) >= afDeadZoneThreshold * 255.0f && afDeadZoneThreshold * 255.0f != 255.0f)
        return (static_cast<float>(aiValue) - afDeadZoneThreshold * 255.0f) / (255.0f - afDeadZoneThreshold * 255.0f);
    return 0.0f;
}

void BSGamepadDevice::SetDirectionRepeatRates(float afRepeatShort, float afRepeatLong, bool abLeft) {
    if (abLeft)
        LTDirectionHandler.SetRepeatRates(afRepeatShort, afRepeatLong);
    else
        RTDirectionHandler.SetRepeatRates(afRepeatShort, afRepeatLong);
}

void BSGamepadDevice::RestoreDirectionRepeatRates(bool abLeft) {
    ThumbstickDirectionHandler *pThumbstickDirectionHandler = &LTDirectionHandler;
    if (!abLeft)
        pThumbstickDirectionHandler = &RTDirectionHandler;
    pThumbstickDirectionHandler->SetRepeatRates(fThumbstickRepeatShort.uValue.f, fThumbstickRepeatLong.uValue.f);
}

ThumbstickDirectionHandler::ThumbstickDirectionHandler() : fRepeatTimer(fThumbstickRepeatLong.Float()),
                                                       fLongRepeatRate(fThumbstickRepeatLong.Float()) {
    float fFloat = fThumbstickRepeatShort.Float();
    eLastPressedDir = DV_NONE;
    uiNumRepeats = 0;
    fHeldTime = 0.0f;
    bRepeat = true;
    bDebounce = false;
    fShortRepeatRate = fFloat;
}

bool ThumbstickDirectionHandler::ShouldSendRepeatEvent(float afHeldDownSecs) {
    float frepeatRatio = fRepeatTimer;
    if (afHeldDownSecs > frepeatRatio) {
        float factor;
        if (static_cast<unsigned int>(uRepeatsUntilShort.uValue.i) > 0) {
            ++uiNumRepeats;
            float ratio = static_cast<float>(uiNumRepeats) / static_cast<unsigned int>(uRepeatsUntilShort.uValue.i);
            factor = BSMIN(ratio, 1.0f);
        } else {
            factor = 1.0f;
        }
        fRepeatTimer = (fShortRepeatRate - fLongRepeatRate) * factor + fLongRepeatRate + frepeatRatio;
        return true;
    }
    return false;
}

void ThumbstickDirectionHandler::ResetRepeat() {
    fRepeatTimer = fLongRepeatRate;
    uiNumRepeats = 0;
    fHeldTime = 0.0f;
}
