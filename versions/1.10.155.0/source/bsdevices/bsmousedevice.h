#pragma once
#include "bsdevices/bsinputdevice.h"

class BSMouseDevice : public BSInputDevice {
public:
    BSMouseDevice();
    virtual void Initialize() = 0;
    virtual void Poll(float) = 0;
    virtual void Shutdown() = 0;
    virtual void ClearInputState() = 0;
};
