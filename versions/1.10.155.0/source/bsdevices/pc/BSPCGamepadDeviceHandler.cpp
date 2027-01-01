#include "bsdevices/bsgamepaddevice.h"
#include "bsdevices/bsinputdevice.h"
#include "bsdevices/pc/bspcgamepaddevicedelegate.h"
#include "bsdevices/pc/bspcgamepaddevicehandler.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"

extern SettingT<INIPrefSettingCollection> bGamepadEnable_G;

BSPCGamepadDeviceHandler::BSPCGamepadDeviceHandler() : pCurrentPCGamePadDelegate(0) {}

void BSPCGamepadDeviceHandler::Poll(float afPollDelta) {
    if (pCurrentPCGamePadDelegate) {
        pCurrentPCGamePadDelegate->SetConnectedState(bConnected);
        pCurrentPCGamePadDelegate->SetDeviceID(_DeviceID);
    }
    if (!bConnected || _DeviceID == -1 || !bGamepadEnable_G.Bool())
        FindConnectedGamepadID();
    if (pCurrentPCGamePadDelegate && pCurrentPCGamePadDelegate->IsConnected() && bGamepadEnable_G.Bool())
        pCurrentPCGamePadDelegate->Poll(afPollDelta);
}

void BSPCGamepadDeviceHandler::Shutdown() {
    if (pCurrentPCGamePadDelegate)
        pCurrentPCGamePadDelegate->Shutdown();
}

void BSPCGamepadDeviceHandler::ClearInputState() {
    if (pCurrentPCGamePadDelegate)
        pCurrentPCGamePadDelegate->ClearInputState();
}

void BSPCGamepadDeviceHandler::SetVibration(float afBigMotor, float afSmallMotor) {
    if (pCurrentPCGamePadDelegate)
        pCurrentPCGamePadDelegate->SetVibration(afBigMotor, afSmallMotor);
}

void BSPCGamepadDeviceHandler::ResetDeviceLight() {
    if (pCurrentPCGamePadDelegate)
        pCurrentPCGamePadDelegate->ResetDeviceLight();
}

void BSPCGamepadDeviceHandler::SetDirectionRepeatRates(float afRepeatShort, float afRepeatLong, bool abLeft) {
    if (pCurrentPCGamePadDelegate)
        pCurrentPCGamePadDelegate->SetDirectionRepeatRates(afRepeatShort, afRepeatLong, abLeft);
}

void BSPCGamepadDeviceHandler::RestoreDirectionRepeatRates(bool abLeft) {
    if (pCurrentPCGamePadDelegate)
        pCurrentPCGamePadDelegate->RestoreDirectionRepeatRates(abLeft);
}
