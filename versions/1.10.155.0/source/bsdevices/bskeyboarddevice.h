#pragma once
#include "bsdevices/bsinputdevice.h"

class NiBinaryStream;

class BSKeyboardDevice : public BSInputDevice {
public:
    BSKeyboardDevice();
    virtual void Initialize() = 0;
    virtual void Poll(float) = 0;
    virtual void Shutdown() = 0;
    virtual void ClearInputState() = 0;
protected:
    void LoadLocaleDiffsFromStream(NiBinaryStream & arStream);
};
