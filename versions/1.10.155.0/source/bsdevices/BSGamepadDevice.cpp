#include "bscore/bsassert.h"
#include "bsdevices/bsgamepaddevice.h"
#include "bsdevices/bsinputdefines.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"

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

void ThumbstickDirectionHandler::ResetRepeat() {
    fRepeatTimer = fLongRepeatRate;
    uiNumRepeats = 0;
    fHeldTime = 0.0f;
}
