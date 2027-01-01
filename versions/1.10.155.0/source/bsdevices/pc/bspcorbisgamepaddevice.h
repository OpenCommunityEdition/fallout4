#pragma once
#include "bsdevices/bsgamepaddevice.h"
#include "bsdevices/pc/bspcgamepaddevicedelegate.h"
#include "external/program_files__x86_/sce/common/external_tools/libscepad_for_pc_games/include/pad.h"


class BSPCOrbisGamepadDevice : public BSPCGamepadDeviceDelegate {
public:
    typedef BSGamepadDevice::GamepadState<ScePadData> PadState;
    virtual void Initialize();
    virtual void Poll(float afPollDelta);
    virtual void Shutdown();
    virtual void ClearInputState();
    virtual void SetVibration(float afBigMotor, float afSmallMotor);
    virtual void SetDeviceLight(const unsigned int (&aiColorA)[3]);
    virtual void ResetDeviceLight();
protected:
    virtual void NormalizeThumbstickValue(int aiXHardware, int aiYHardware, float & arfXOut, float & arfYOut) const;
    BSGamepadDevice::GamepadState<ScePadData> PrevState;  // 0xb8
    BSGamepadDevice::GamepadState<ScePadData> CurrState;  // 0x148
};
