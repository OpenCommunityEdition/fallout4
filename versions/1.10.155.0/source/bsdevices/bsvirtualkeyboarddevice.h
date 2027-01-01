#pragma once
#include "bsdevices/bskeyboarddevice.h"

class BSVirtualKeyboardDevice : public BSKeyboardDevice {
public:
    struct kbInfo {
        kbInfo() :
            pDefault(0),
            pfCbDone(0),
            pfCbUserCancel(0),
            pCbData(0),
            maxLen(64),
            vOffset(0),
            LengthIndicatorVisibility(false),
            IsPasswordField(false) {
        }
        const char * pDefault;  // 0x0
        void (*pfCbDone)(void *, const char *);  // 0x8
        void (*pfCbUserCancel)(void *, const char *);  // 0x10
        void * pCbData;  // 0x18
        unsigned int maxLen;  // 0x20
        unsigned int vOffset;  // 0x24
        bool LengthIndicatorVisibility;  // 0x28
        bool IsPasswordField;  // 0x29
    };
    virtual void Start(const BSVirtualKeyboardDevice::kbInfo *) = 0;
protected:
    virtual void Stop() = 0;
    virtual void UserCancelled() = 0;
public:
    BSVirtualKeyboardDevice();
    virtual void Initialize() = 0;
    virtual void Poll(float) = 0;
    virtual void Shutdown() = 0;
    virtual void ClearInputState() = 0;
};
