#pragma once
#include <windows.h>
#include <xinput.h>
#include "bsdevices/bsgamepaddevice.h"
#include "bsdevices/pc/bspcgamepaddevicedelegate.h"

struct _XINPUT_STATE;

class BSPCGamepadDevice : public BSPCGamepadDeviceDelegate {
public:
    virtual void Initialize();
    virtual void Poll(float afPollDelta);
    virtual void Shutdown();
    virtual void ClearInputState();
    virtual void SetVibration(float afBigMotor, float afSmallMotor);
protected:
    BSGamepadDevice::GamepadState<_XINPUT_STATE> PrevState;  // 0xb8
    BSGamepadDevice::GamepadState<_XINPUT_STATE> CurrState;  // 0xe0
};
