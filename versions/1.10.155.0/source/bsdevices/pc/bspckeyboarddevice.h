#pragma once
#include <windows.h>
#include "bsdevices/bskeyboarddevice.h"

class BSPCKeyboardDevice : public BSKeyboardDevice {
public:
    virtual void Initialize();
    virtual void Poll(float afPollDelta);
    virtual void Shutdown();
    virtual void ClearInputState();
    void ProcessWinPCRawInput(const tagRAWINPUT * apInputData);
    void ProcessWinPCCharInput(unsigned __int64 awParam, __int64 alParam);
protected:
    static const unsigned int c_uiNumKeys_S;
    bool pPrevKeyboardStateA[256];  // 0x70
    bool pCurrKeyboardStateA[256];  // 0x170
};
