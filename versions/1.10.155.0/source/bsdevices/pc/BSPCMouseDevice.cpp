#include <windows.h>
#include "bsdevices/pc/bspcmousedevice.h"
#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bBackgroundMouse_G("bBackgroundMouse:Controls", false);

void BSPCMouseDevice::Initialize() {
    ClearInputState();
}

void BSPCMouseDevice::Shutdown() {}

void BSPCMouseDevice::ProcessWinPCRawInput(const tagRAWINPUT *apInputData) {
    if ((apInputData->data.hid.dwCount & 1) != 0)
        byCurrButtonFlags |= 1;
    if ((apInputData->data.hid.dwCount & 2) != 0)
        byCurrButtonFlags &= ~0x1;
    if ((apInputData->data.hid.dwCount & 4) != 0)
        byCurrButtonFlags |= 2;
    if ((apInputData->data.hid.dwCount & 8) != 0)
        byCurrButtonFlags &= ~0x2;
    if ((apInputData->data.hid.dwCount & 0x10) != 0)
        byCurrButtonFlags |= 4;
    if ((apInputData->data.hid.dwCount & 0x20) != 0)
        byCurrButtonFlags &= ~0x4;
    if ((apInputData->data.hid.dwCount & 0x40) != 0)
        byCurrButtonFlags |= 8;
    if ((apInputData->data.hid.dwCount & 0x80) != 0)
        byCurrButtonFlags &= ~0x8;
    if ((apInputData->data.keyboard.Reserved & 0x100) != 0)
        byCurrButtonFlags |= 0x10;
    if ((apInputData->data.keyboard.Reserved & 0x200) != 0)
        byCurrButtonFlags &= ~0x10;
    if (apInputData->data.keyboard.Reserved == 1024)
        sWheelDelta = apInputData->data.keyboard.VKey;
    if (apInputData->data.keyboard.MakeCode == 0) {
        lAccumMouseMoveX += apInputData->data.keyboard.ExtraInformation;
        lAccumMouseMoveY += apInputData->data.mouse.lLastY;
    }
}

void BSPCMouseDevice::ProcessWinPCStandardInput(unsigned __int64 awParam, __int64 alParam) {
    uiCurrCursorPosX = static_cast<short>(static_cast<unsigned short>(alParam));
    uiCurrCursorPosY = static_cast<short>(static_cast<unsigned __int64>(alParam) >> 16);
}

void BSPCMouseDevice::ClearInputState() {
    byPrevButtonFlags = 0;
    byCurrButtonFlags = 0;
    sWheelDelta = 0;
    lAccumMouseMoveX = 0;
    uiCurrCursorPosX = -1;
    uiCurrCursorPosY = -1;
    lAccumMouseMoveY = 0;
}

void BSPCMouseDevice::PerFrameReset() {
    uiCurrCursorPosX = -1;
    uiCurrCursorPosY = -1;
    sWheelDelta = 0;
    lAccumMouseMoveX = 0;
    lAccumMouseMoveY = 0;
    byPrevButtonFlags = byCurrButtonFlags;
}
