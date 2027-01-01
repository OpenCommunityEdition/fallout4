#pragma once
#include "bsdevices/bsgamepaddevice.h"

class BSPCGamepadDeviceDelegate;

class BSPCGamepadDeviceHandler : public BSGamepadDevice {
public:
    virtual void FindConnectedGamepadID();
    BSPCGamepadDeviceHandler();
    virtual ~BSPCGamepadDeviceHandler();
    virtual void Initialize();
    virtual void Poll(float afPollDelta);
    virtual void Shutdown();
    virtual void ClearInputState();
    virtual void SetVibration(float afBigMotor, float afSmallMotor);
    virtual void SetDirectionRepeatRates(float afRepeatShort, float afRepeatLong, bool abLeft);
    virtual void RestoreDirectionRepeatRates(bool abLeft);
    virtual void SetDeviceLight(const unsigned int (&aiColorA)[3]);
    virtual void ResetDeviceLight();
protected:
    BSPCGamepadDeviceDelegate * pCurrentPCGamePadDelegate;  // 0xb0
};
