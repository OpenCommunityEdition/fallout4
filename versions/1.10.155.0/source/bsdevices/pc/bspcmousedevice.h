#pragma once
#include <windows.h>
#include "bsdevices/bsmousedevice.h"

class BSPCMouseDevice : public BSMouseDevice {
public:
    virtual void Initialize();
    virtual void Poll(float afPollDelta);
    virtual void Shutdown();
    virtual void ClearInputState();
    void ProcessWinPCRawInput(const tagRAWINPUT * apInputData);
    void ProcessWinPCStandardInput(unsigned __int64 awParam, __int64 alParam);
protected:
    void PerFrameReset();
    unsigned char byPrevButtonFlags;  // 0x70
    unsigned char byCurrButtonFlags;  // 0x71
    short sWheelDelta;  // 0x72
    long lAccumMouseMoveX;  // 0x74
    long lAccumMouseMoveY;  // 0x78
    int uiCurrCursorPosX;  // 0x7c
    int uiCurrCursorPosY;  // 0x80
};
