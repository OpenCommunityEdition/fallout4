#include "bsdevices/bsinputevent.h"
#include "bsmain/xinisetting.h"
#include "game/interface/menucontrols.h"
#include "game/interface/menucontrols.local.h"

SettingT<INISettingCollection> fKeyboardRepeatDelay_G("fKeyboardRepeatDelay:Controls", 0.3f);
SettingT<INISettingCollection> fKeyboardRepeatRate_G("fKeyboardRepeatRate:Controls", 0.05f);
SettingT<INISettingCollection> fPipboyLightDelay("fPipboyLightDelay:Controls", 0.3f);
SettingT<INISettingCollection> fPermitPipboyInvocationTimer("fPipboyZoomDelay:Controls", 0.18f);
SettingT<INISettingCollection> fFavoritesGamepadDelay("fFavoritesGamepadDelay:Controls", 0.3f);

ScreenshotHandler::ScreenshotHandler() {
    InputEventHandlingEnabled = true;
    bScreenshotQueued = false;
    bMultiScreenshotQueued = false;
}

void MenuControls::PerFrameReset() {
    MenuOpenHandler::bMenuOpenedThisFrame = false;
}
