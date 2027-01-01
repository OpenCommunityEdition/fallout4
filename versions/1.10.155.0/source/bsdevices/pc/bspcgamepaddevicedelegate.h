#pragma once
#include "bsdevices/bsgamepaddevice.h"

class BSPCGamepadDeviceHandler;

class BSPCGamepadDeviceDelegate : public BSGamepadDevice {
public:
    virtual void Initialize() {}
    virtual void Poll(float afPollDelta) {}
    virtual void Shutdown() {}
    virtual void ClearInputState() {}
    virtual void SetVibration(float afBigMotor, float afSmallMotor) {}
    void SetDeviceID(unsigned int auiDeviceId) { _DeviceID = auiDeviceId; }
    void SetConnectedState(bool abConnected) { bConnected = abConnected; }
    void SetGamepadDeviceHandler(BSPCGamepadDeviceHandler * apDeviceHandler) { pGamepadDeviceHandler = apDeviceHandler; }
protected:
    BSPCGamepadDeviceHandler * pGamepadDeviceHandler;  // 0xb0
};
