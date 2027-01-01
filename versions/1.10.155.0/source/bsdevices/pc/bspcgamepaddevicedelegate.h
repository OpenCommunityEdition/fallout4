#pragma once
#include "bsdevices/bsgamepaddevice.h"

class BSPCGamepadDeviceHandler;

class BSPCGamepadDeviceDelegate : public BSGamepadDevice {
public:
    virtual void Initialize();
    virtual void Poll(float afPollDelta);
    virtual void Shutdown();
    virtual void ClearInputState();
    virtual void SetVibration(float afBigMotor, float afSmallMotor);
    void SetDeviceID(unsigned int auiDeviceId);
    void SetConnectedState(bool abConnected);
    void SetGamepadDeviceHandler(BSPCGamepadDeviceHandler * apDeviceHandler);
protected:
    BSPCGamepadDeviceHandler * pGamepadDeviceHandler;  // 0xb0
};
