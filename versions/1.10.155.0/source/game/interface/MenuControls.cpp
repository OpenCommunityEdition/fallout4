#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/xinisetting.h"
#include "game/interface/menucontrols.h"
#include "game/interface/menucontrols.local.h"

SettingT<INISettingCollection> fKeyboardRepeatDelay_G("fKeyboardRepeatDelay:Controls", 0.3f);
SettingT<INISettingCollection> fKeyboardRepeatRate_G("fKeyboardRepeatRate:Controls", 0.05f);
SettingT<INISettingCollection> fPipboyLightDelay("fPipboyLightDelay:Controls", 0.3f);
SettingT<INISettingCollection> fPermitPipboyInvocationTimer("fPipboyZoomDelay:Controls", 0.18f);
SettingT<INISettingCollection> fFavoritesGamepadDelay("fFavoritesGamepadDelay:Controls", 0.3f);

bool DisconnectHandler::ShouldHandleEvent(const InputEvent *apEvent) {
    return apEvent->QEventType() == IET_DEVICE_CONNECT;
}

CameraZoomHandler::CameraZoomHandler() : fDisablePipboyOnZoomTimer(0.0f) {
    spInputLayer = 0;
}

ScreenshotHandler::ScreenshotHandler() {
    InputEventHandlingEnabled = true;
    bScreenshotQueued = false;
    bMultiScreenshotQueued = false;
}

void MenuControls::PerFrameReset() {
    MenuOpenHandler::bMenuOpenedThisFrame = false;
}

bool MenuControls::IsScreenshotQueued() {
    if (pScreenshotHandler && pScreenshotHandler->bScreenshotQueued) {
        pScreenshotHandler->bScreenshotQueued = false;
        return true;
    }
    return false;
}

bool MenuControls::IsMultiScreenshotQueued() {
    if (pScreenshotHandler && pScreenshotHandler->bMultiScreenshotQueued) {
        pScreenshotHandler->bMultiScreenshotQueued = false;
        return true;
    }
    return false;
}

bool MenuControls::QueueScreenshot() {
    if (pScreenshotHandler && !pScreenshotHandler->bScreenshotQueued) {
        pScreenshotHandler->bScreenshotQueued = true;
        return true;
    }
    return false;
}
