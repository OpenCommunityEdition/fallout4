#pragma once
#include "bsdevices/bsvirtualkeyboarddevice.h"

class BSPCVirtualKeyboardDevice : public BSVirtualKeyboardDevice {
public:
    BSPCVirtualKeyboardDevice();
    virtual ~BSPCVirtualKeyboardDevice();
    virtual void Initialize();
    virtual void Shutdown();
    virtual void ClearInputState();
    virtual void Poll(float afPollDelta);
    virtual void Start(const BSVirtualKeyboardDevice::kbInfo * apKbInfo);
protected:
    virtual void Stop();
    virtual void UserCancelled();
};
